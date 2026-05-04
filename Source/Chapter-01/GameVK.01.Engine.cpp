module;

#include <Common/GameVK.Common.h>

module GameVK.Engine01;

import GameVK.Common;
import GameVK.Window;
import GameVK.VulkanTools;

using namespace GameVK;

namespace GameVK
{
	Vulkan01Engine::Vulkan01Engine()
	{
		
	}

	Vulkan01Engine::~Vulkan01Engine()
	{
	
	}

	Vulkan01Engine& Vulkan01Engine::Get()
	{
		return *loaded_engine;
	}

	void Vulkan01Engine::Initialize()
	{
		if (loaded_engine == nullptr) throw;

		this->InitializeWindowHandler();

		this->InitiatizeVulkan();
		this->InitiatizeSwapchain();
		this->InitiatizeCommands();
		this->InitiatizeSyncStructures();

		self.is_initialized = true;
	}

	bool Vulkan01Engine::ProcessEvent(SDL_Event& event)
	{
		self.GetWindow().Event(event);

		if (event.type == SDL_EVENT_QUIT) return true;

		if (event.type == SDL_EVENT_WINDOW_MINIMIZED) self.stop_rendering = true;
		if (event.type == SDL_EVENT_WINDOW_RESTORED) self.stop_rendering = false;

		return false;
	}

	void Vulkan01Engine::Update()
	{
		if (self.stop_rendering)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(100));
			return;
		}
		this->Iterate();
		this->Draw();

		self.frame_number++;
	}

	void Vulkan01Engine::Quit()
	{
		if (!self.is_initialized) return;

		this->CleanUp();

		self.GetWindow().Quit();
	}

	void Vulkan01Engine::InitializeWindowHandler()
	{
		self.GetWindow().InitWithConfig(self.window_config);
	}
	
	void Vulkan01Engine::Iterate()
	{
	
	}

	void Vulkan01Engine::Draw()
	{
		auto& current_frame = self.GetCurrentFrame();

		// 1. Attendre la frame précédente
		auto wait_result = self.device.waitForFences(
			current_frame.render_fence, true, std::numeric_limits<u64>::max());
		if (wait_result != vk::Result::eSuccess) {
			spdlog::error("waitForFences failed: {}", vk::to_string(wait_result));
			return;
		}
		self.device.resetFences(current_frame.render_fence);

		// 2. Acquérir l'image
		auto [acquire_result, swap_image_index] = self.device.acquireNextImageKHR(
			self.swapchain,
			std::numeric_limits<u64>::max(),
			current_frame.swap_semaphore,
			nullptr);

		if (acquire_result != vk::Result::eSuccess &&
			acquire_result != vk::Result::eSuboptimalKHR) {
			spdlog::error("acquireNextImageKHR failed: {}", vk::to_string(acquire_result));
			return;
		}

		auto current_swap_image = self.swap_images[swap_image_index];

		// 3. Reset + begin command buffer
		auto& command_buffer = current_frame.main_command_buffer;
		command_buffer.reset();

		auto command_begin_info = vk::CommandBufferBeginInfo{}
		.setFlags(vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
		command_buffer.begin(command_begin_info);

		// 4. Transitions et rendu
		GameVK::Utils::TransitionImage(
			command_buffer,
			current_swap_image,
			vk::ImageLayout::eUndefined,
			vk::ImageLayout::eGeneral);

		float flash = glm::abs(glm::sin(self.frame_number / 120.f));
		vk::ClearColorValue clear_value{0.0f, 0.0f, flash, 1.0f};

		auto subresource_range = Initializer::ImageSubresourceRange(vk::ImageAspectFlagBits::eColor);

		command_buffer.clearColorImage(
			current_swap_image, vk::ImageLayout::eGeneral, clear_value, subresource_range);

		GameVK::Utils::TransitionImage(
			command_buffer,
			current_swap_image,
			vk::ImageLayout::eGeneral,
			vk::ImageLayout::ePresentSrcKHR);

		command_buffer.end();

		auto command_submit_info = Initializer::CommandBufferSubmitInfo(command_buffer);

		auto wait_semaphore_submit_info = Initializer::SemaphoreSubmitInfo(
			vk::PipelineStageFlagBits2::eColorAttachmentOutput,
			current_frame.swap_semaphore
		);
		auto signal_semaphore_submit_info = Initializer::SemaphoreSubmitInfo(
			vk::PipelineStageFlagBits2::eAllGraphics,
			current_frame.render_semaphore
		);

		auto submit_info = Initializer::SubmitInfo2(
			command_submit_info, wait_semaphore_submit_info, signal_semaphore_submit_info
		);

		self.graphics_queue.submit2(submit_info, current_frame.render_fence);

		auto present_info = vk::PresentInfoKHR{}
			.setSwapchains(self.swapchain)
			.setWaitSemaphores(current_frame.render_semaphore)
			.setImageIndices(swap_image_index);

		auto present_result = self.graphics_queue.presentKHR(present_info);


	}

	void Vulkan01Engine::CleanUp()
	{
		for (auto frame : self.frames)
		{
			self.device.destroyCommandPool(frame.command_pool);
			self.device.destroyFence(frame.render_fence);
			self.device.destroySemaphore(frame.render_semaphore);
			self.device.destroySemaphore(frame.swap_semaphore);
		}
		this->DestroySwapchain();
		self.device.destroy();

		self.instance.destroySurfaceKHR(self.surface);
		vkb::destroy_debug_utils_messenger(self.instance, self.debug_messenger);
		self.instance.destroy();
	}

	void Vulkan01Engine::InitiatizeVulkan()
	{
		vkb::Instance vkb_instance;
		{
			auto result = vkb::InstanceBuilder{}
				.set_app_name("GameVK Engine")
				.set_app_version(1, 0, 0)
				.request_validation_layers(self.use_val_layers)
				.use_default_debug_messenger()
				.require_api_version(1, 3, 0)
				.build();

			if (!result) {
				spdlog::error("vkb::InstanceBuilder failed: {}", result.error().message());
				abort();
			}
			vkb_instance = result.value();
		}

		self.instance = vk::Instance(vkb_instance.instance);
		self.debug_messenger = vk::DebugUtilsMessengerEXT(vkb_instance.debug_messenger);

		VkSurfaceKHR csurface = VK_NULL_HANDLE;
		if (!SDL_Vulkan_CreateSurface(self.GetWindow().GetHandle(),
			vkb_instance.instance, nullptr, &csurface)) {
			spdlog::error("SDL_Vulkan_CreateSurface failed: {}", SDL_GetError());
			abort();
		}
		self.surface = vk::SurfaceKHR(csurface);

		auto features13 = vk::PhysicalDeviceVulkan13Features{}
			.setDynamicRendering(true)
			.setSynchronization2(true);

		auto features12 = vk::PhysicalDeviceVulkan12Features{}
			.setBufferDeviceAddress(true)
			.setDescriptorIndexing(true);

		vkb::PhysicalDevice selected_gpu = vkb::PhysicalDeviceSelector{ vkb_instance }
			.set_minimum_version(1, 3)
			.set_required_features_13(features13)
			.set_required_features_12(features12)
			.set_surface(csurface)
			.select()
			.value();

		vkb::Device vkb_device = vkb::DeviceBuilder{ selected_gpu }.build().value();

		self.chosen_gpu = vk::PhysicalDevice(selected_gpu.physical_device);
		self.device = vk::Device(vkb_device.device);

		self.graphics_queue = vkb_device.get_queue(vkb::QueueType::graphics).value();
		self.gph_qf_index = vkb_device.get_queue_index(vkb::QueueType::graphics).value();
	}

	void Vulkan01Engine::InitiatizeSwapchain()
	{
		auto extent = self.GetWindow().GetExtent();
		this->CreateSwapchain(extent);
	}

	void Vulkan01Engine::InitiatizeCommands()
	{
		auto pool_info = Initializer::CommandPoolCreateInfo(
			self.gph_qf_index,
			vk::CommandPoolCreateFlagBits::eResetCommandBuffer
		);

		for (u32 it = 0; it < GameVK::FRAME_OVERLAP; it++)
		{
			self.frames[it].command_pool = self.device.createCommandPool(pool_info);

			auto alloc_info = Initializer::CommandBufferAllocateInfo(self.frames[it].command_pool, 1);

			self.frames[it].main_command_buffer = self.device.allocateCommandBuffers(alloc_info)[0];
		}
	} 

	void Vulkan01Engine::InitiatizeSyncStructures()
	{
		auto fence_info = Initializer::FenceCreateInfo(
			vk::FenceCreateFlagBits::eSignaled
		);

		auto semaphore_info = Initializer::SemaphoreCreateInfo({});

		for (auto& frame : self.frames)
		{
			frame.swap_semaphore = self.device.createSemaphore(semaphore_info);
			frame.render_semaphore = self.device.createSemaphore(semaphore_info);

			frame.render_fence = self.device.createFence(fence_info);
		}
	}

	void Vulkan01Engine::CreateSwapchain(u32vec2 in_extent)
	{
		const vk::PhysicalDevice gpu = self.chosen_gpu;
		const vk::Device device = self.device;
		const vk::SurfaceKHR surface = self.surface;

		auto capabilities = gpu.getSurfaceCapabilitiesKHR(surface);
		auto formats = gpu.getSurfaceFormatsKHR(surface);

		vk::SurfaceFormatKHR chosen_format = formats[0];
		for (const auto& f : formats) {
			if (f.format == vk::Format::eB8G8R8A8Unorm &&
				f.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear) {
				chosen_format = f;
				break;
			}
		}
		self.swap_image_format = chosen_format.format;

		vk::Extent2D chosen_extent;
		if (capabilities.currentExtent.width != UINT32_MAX) {
			chosen_extent = capabilities.currentExtent;
		}
		else {
			chosen_extent.width = std::clamp(in_extent.x,
				capabilities.minImageExtent.width,
				capabilities.maxImageExtent.width);
			chosen_extent.height = std::clamp(in_extent.y,
				capabilities.minImageExtent.height,
				capabilities.maxImageExtent.height);
		}
		self.swap_image_extent = chosen_extent;

		u32 image_count = capabilities.minImageCount + 1;
		if (capabilities.maxImageCount > 0 && image_count > capabilities.maxImageCount) {
			image_count = capabilities.maxImageCount;
		}

		auto swapchain_info = vk::SwapchainCreateInfoKHR{}
			.setSurface(surface)
			.setMinImageCount(image_count)
			.setImageFormat(chosen_format.format)
			.setImageColorSpace(chosen_format.colorSpace)
			.setImageExtent(chosen_extent)
			.setImageArrayLayers(1)
			.setImageUsage(
				vk::ImageUsageFlagBits::eTransferDst | 
				vk::ImageUsageFlagBits::eColorAttachment)
			.setImageSharingMode(vk::SharingMode::eExclusive)
			.setPreTransform(capabilities.currentTransform)
			.setCompositeAlpha(vk::CompositeAlphaFlagBitsKHR::eOpaque)
			.setPresentMode(vk::PresentModeKHR::eFifo)
			.setClipped(true);

		self.swapchain = self.device.createSwapchainKHR(swapchain_info);

		auto images = self.device.getSwapchainImagesKHR(self.swapchain);
		self.swap_images.clear();
		self.swap_image_views.clear();
		self.swap_images.reserve(images.size());
		self.swap_image_views.reserve(images.size());

		auto subresource_range = vk::ImageSubresourceRange{}
			.setAspectMask(vk::ImageAspectFlagBits::eColor)
			.setBaseMipLevel(0)
			.setLevelCount(1)
			.setBaseArrayLayer(0)
			.setLayerCount(1);

		for (vk::Image image : images) {
			self.swap_images.push_back(image);

			auto view_info = vk::ImageViewCreateInfo{}
				.setImage(image)
				.setViewType(vk::ImageViewType::e2D)
				.setFormat(self.swap_image_format)
				.setSubresourceRange(subresource_range);
			
			vk::ImageView view = self.device.createImageView(view_info);
			self.swap_image_views.push_back(view);
		}
	}

	void Vulkan01Engine::DestroySwapchain()
	{
		for (vk::ImageView view : self.swap_image_views)
		{
			self.device.destroyImageView(view);
		}
		self.device.destroySwapchainKHR(self.swapchain);

		self.swap_images.clear();
		self.swap_image_views.clear();
	}
}
