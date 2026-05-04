module;

#include <Common/GameVK.Common.h>

module GameVK.Engine03; // learn stap version

import GameVK.Common;
import GameVK.Window;
import GameVK.VulkanTools;

using namespace GameVK;

namespace GameVK
{
	Vulkan03Engine::Vulkan03Engine()
	{
		
	}

	Vulkan03Engine::~Vulkan03Engine()
	{
	
	}

	Vulkan03Engine& Vulkan03Engine::Get()
	{
		return *loaded_engine;
	}

	void Vulkan03Engine::Initialize()
	{
		if (loaded_engine == nullptr) throw;

		this->InitializeWindowHandler();

		this->InitiatizeVulkan();
		this->InitiatizeSwapchain();
		this->InitiatizeCommands();
		this->InitiatizeSyncStructures();
		this->InitializeDescriptors();
		this->InitializePipeline();
		this->InitializeImgui();

		self.is_initialized = true;
	}

	bool Vulkan03Engine::ProcessEvent(SDL_Event& event)
	{
		self.GetWindow().Event(event);

		if (event.type == SDL_EVENT_QUIT) return true;

		ImGui_ImplSDL3_ProcessEvent(&event);

		if (event.type == SDL_EVENT_WINDOW_MINIMIZED) self.stop_rendering = true;
		if (event.type == SDL_EVENT_WINDOW_RESTORED) self.stop_rendering = false;

		return false;
	}

	void Vulkan03Engine::Update()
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

	void Vulkan03Engine::Quit()
	{
		if (!self.is_initialized) return;

		self.device.waitIdle();
		self.deletion_queue.ExecuteAllAndFlush();
		this->CleanUp();

		self.GetWindow().Quit();
	}

	void Vulkan03Engine::InitializeWindowHandler()
	{
		self.GetWindow().InitWithConfig(self.window_config);
	}
	
	void Vulkan03Engine::Iterate()
	{
		self.timer.Tick();

		ImGui_ImplVulkan_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();

		if (ImGui::Begin("background")) {
			
			ComputeEffect& selected = self.compute_effect_list[self.cuurent_compute_effect_index];

			ImGui::Text("fps: %i", self.timer.GetFPS());

			ImGui::Text("Selected effect: ", selected.name);

			ImGui::SliderInt("Effect Index", &self.cuurent_compute_effect_index, 0, 
				static_cast<i32>(self.compute_effect_list.size() - 1));

			ImGui::InputFloat4("data1", (float*)&selected.data.data1);
			ImGui::InputFloat4("data2", (float*)&selected.data.data2);
			ImGui::InputFloat4("data3", (float*)&selected.data.data3);
			ImGui::InputFloat4("data4", (float*)&selected.data.data4);
		}
		ImGui::End();

		ImGui::Render();
	}

	void Vulkan03Engine::Draw()
	{
		auto& current_frame = self.GetCurrentFrame();
		auto& current_swap_data = self.GetCurrentSwapImageData();

		// 1. Attendre la frame précédente
		auto wait_result = self.device.waitForFences( // crash here. Access violation error!
			current_frame.render_fence, true, std::numeric_limits<u64>::max());
		if (wait_result != vk::Result::eSuccess) {
			spdlog::error("waitForFences failed: {}", vk::to_string(wait_result));
			return;
		}
		current_frame.deletion_queue.ExecuteAllAndFlush();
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
		auto current_swap_image_view = self.swap_image_views[swap_image_index];

		self.draw_extent.width = self.draw_image.extent.width;
		self.draw_extent.height = self.draw_image.extent.height;

		// 3. Reset + begin command buffer
		auto& command_buffer = current_frame.main_command_buffer;
		command_buffer.reset();

		auto command_begin_info = Initializer::CommandBufferBeginInfo(
			nullptr, vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
		command_buffer.begin(command_begin_info);

		{

			DrawBackgroundParamInfo draw_back_param{
				.cmdb = command_buffer,
				.curr_swap_image = current_swap_image,
				.curr_frame = current_frame,
				.curr_swapd = current_swap_data
			};

			Utils::TransitionImage(command_buffer, 
				self.draw_image.image, vk::ImageLayout::eUndefined, vk::ImageLayout::eGeneral);

			this->DrawBackground(draw_back_param);

			Utils::TransitionImage(command_buffer, 
				self.draw_image.image, vk::ImageLayout::eGeneral, vk::ImageLayout::eTransferSrcOptimal);
			GameVK::Utils::TransitionImage(command_buffer, 
				current_swap_image, vk::ImageLayout::eUndefined, vk::ImageLayout::eTransferDstOptimal);

			Utils::BlitImageToImage(command_buffer, self.draw_image.image, current_swap_image,
				self.draw_extent, self.swap_image_extent, vk::Filter::eNearest);

			Utils::TransitionImage(command_buffer,
				current_swap_image, vk::ImageLayout::eTransferDstOptimal, vk::ImageLayout::eColorAttachmentOptimal);

			this->DrawImgui(command_buffer, current_swap_image_view);

			GameVK::Utils::TransitionImage(command_buffer,
				current_swap_image, vk::ImageLayout::eColorAttachmentOptimal, vk::ImageLayout::ePresentSrcKHR);
		}

		command_buffer.end();

		auto command_submit_info = Initializer::CommandBufferSubmitInfo(command_buffer);

		auto wait_semaphore_submit_info = Initializer::SemaphoreSubmitInfo(
			vk::PipelineStageFlagBits2::eColorAttachmentOutput,
			current_frame.swap_semaphore
		);
		auto signal_semaphore_submit_info = Initializer::SemaphoreSubmitInfo(
			vk::PipelineStageFlagBits2::eAllGraphics,
			current_swap_data.cmdbuff_finish_exe_semaphore
		);

		auto submit_info = Initializer::SubmitInfo2(
			command_submit_info, wait_semaphore_submit_info, signal_semaphore_submit_info
		);

		self.graphics_queue.submit2(submit_info, current_frame.render_fence);

		auto present_info = vk::PresentInfoKHR{}
			.setSwapchains(self.swapchain)
			.setWaitSemaphores(current_swap_data.cmdbuff_finish_exe_semaphore)
			.setImageIndices(swap_image_index);

		auto present_result = self.graphics_queue.presentKHR(present_info);
	}

	void Vulkan03Engine::DrawBackground(DrawBackgroundParamInfo param)
	{
		auto command_buffer		= param.cmdb;
		auto curr_frame			= param.curr_frame; 
		auto curr_swap_data		= param.curr_swapd;
		auto& draw_image 		= self.draw_image;
		auto time				= self.timer.GetTotalTimeF32();
		//auto curr_swap_image	= param.curr_swap_image;
		
		auto pipeline = self.compute_effect_list[self.cuurent_compute_effect_index].pipeline;
		auto pipeline_layout = self.compute_effect_list[self.cuurent_compute_effect_index].layout;

		command_buffer.bindPipeline(vk::PipelineBindPoint::eCompute, pipeline);
		command_buffer.bindDescriptorSets(
			vk::PipelineBindPoint::eCompute,
			pipeline_layout, 0,
			self.draw_image_descriptors, {});
		
		self.compute_effect_list[self.cuurent_compute_effect_index].data.data4.x = time;

		command_buffer.pushConstants<GameVK::ComputePushConstants>(
			pipeline_layout,
			vk::ShaderStageFlagBits::eCompute,
			0,
			self.compute_effect_list[self.cuurent_compute_effect_index].data);

		command_buffer.dispatch(
			static_cast<u32>(glm::ceil(self.draw_extent.width / 16.0)),
			static_cast<u32>(glm::ceil(self.draw_extent.height / 16.0)),
			1);
	}

	void Vulkan03Engine::CleanUp()
	{
		for (auto frame : self.frames)
		{
			self.device.destroyCommandPool(frame.command_pool);
			self.device.destroyFence(frame.render_fence);
			//self.device.destroySemaphore(frame.render_semaphore);
			self.device.destroySemaphore(frame.swap_semaphore);
		}
		for (auto& swap_img_data : self.swap_image_datas)
		{
			self.device.destroySemaphore(swap_img_data.cmdbuff_finish_exe_semaphore);
		}
		this->DestroySwapchain();
		self.device.destroy();

		self.instance.destroySurfaceKHR(self.surface);
		vkb::destroy_debug_utils_messenger(self.instance, self.debug_messenger);
		self.instance.destroy();
	}

	void Vulkan03Engine::InitiatizeVulkan()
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

		vma::AllocatorCreateFlags alloc_flags =
			vma::AllocatorCreateFlagBits::eBufferDeviceAddress;

		auto alloc_info = vma::AllocatorCreateInfo{}
			.setFlags(vma::AllocatorCreateFlagBits::eBufferDeviceAddress)
			.setPhysicalDevice(self.chosen_gpu)
			.setDevice(self.device)
			.setInstance(self.instance)
			.setVulkanApiVersion(vk::ApiVersion13);
		
		self.memory_allocator = vma::createAllocator(alloc_info);

		self.deletion_queue.PushFunction(
			[this]() 
			{
				vmaDestroyAllocator(this->self.memory_allocator);
			}
		);
	}

	void Vulkan03Engine::InitiatizeSwapchain()
	{
		auto extent = self.GetWindow().GetExtent();
		this->CreateSwapchain(extent);
	}

	void Vulkan03Engine::InitiatizeCommands()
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

		/* Imgui */ {
			self.imm_command_pool = self.device.createCommandPool(pool_info);

			auto cmd_alloc_info = Initializer::CommandBufferAllocateInfo(self.imm_command_pool, 1);

			self.imm_command_buffer = self.device.allocateCommandBuffers(cmd_alloc_info).front();

			self.deletion_queue.PushFunction(
				[this]()
				{
					self.device.destroyCommandPool(self.imm_command_pool);
				}
			);
		}
	} 

	void Vulkan03Engine::InitiatizeSyncStructures()
	{
		auto fence_info = Initializer::FenceCreateInfo(
			vk::FenceCreateFlagBits::eSignaled
		);

		auto semaphore_info = Initializer::SemaphoreCreateInfo({});

		for (auto& frame : self.frames)
		{
			frame.swap_semaphore = self.device.createSemaphore(semaphore_info);
			//frame.render_semaphore = self.device.createSemaphore(semaphore_info);

			frame.render_fence = self.device.createFence(fence_info);
		}

		for (auto& swap_img_data : self.swap_image_datas)
		{
			swap_img_data.cmdbuff_finish_exe_semaphore = self.device.createSemaphore(semaphore_info);
		}

		/* Imgui */ {
			self.imm_fence = self.device.createFence(fence_info);

			self.deletion_queue.PushFunction(
				[this]()
				{
					self.device.destroyFence(self.imm_fence);
				}
			);
		}
	}

	void Vulkan03Engine::InitializeDescriptors()
	{
		std::vector<Descriptors::DescriptorAllocator::PoolSizeRatio> size_ratios = {
			{.desc_type = vk::DescriptorType::eStorageImage, .ratio = 1}
		};

		self.global_descriptor_allocator.InitPool(self.device, 10, size_ratios);

		{
			Descriptors::DescriptorLayoutBuilder layout_builder;
			layout_builder.AddBinding(0, vk::DescriptorType::eStorageImage);
			self.draw_image_descriptor_layout = layout_builder.Build(self.device, vk::ShaderStageFlagBits::eCompute);
		}

		self.draw_image_descriptors = self.global_descriptor_allocator.Allocate(
			self.device, self.draw_image_descriptor_layout);

		auto draw_image_write = vk::WriteDescriptorSet{}
			.setImageInfo(vk::DescriptorImageInfo{}
				.setImageLayout(vk::ImageLayout::eGeneral)
				.setImageView(self.draw_image.view))
			.setDstBinding(0)
			.setDstSet(self.draw_image_descriptors)
			.setDescriptorType(vk::DescriptorType::eStorageImage)
			.setDescriptorCount(1);

		self.device.updateDescriptorSets(draw_image_write, {});

		self.deletion_queue.PushFunction(
			[this]()
			{
				self.global_descriptor_allocator.DestroyPool(self.device);
				self.device.destroyDescriptorSetLayout(self.draw_image_descriptor_layout);
			}
		);
	}

	void Vulkan03Engine::InitializePipeline()
	{
		this->InitializePipelineBackground();
	}

	void Vulkan03Engine::InitializePipelineBackground()
	{
		{
			auto push_const_range = vk::PushConstantRange{}
				.setStageFlags(vk::ShaderStageFlagBits::eCompute)
				.setOffset(0)
				.setSize(sizeof(GameVK::ComputePushConstants));

			auto compute_layout_info = vk::PipelineLayoutCreateInfo{}
				.setPushConstantRanges(push_const_range)
				.setSetLayouts(self.draw_image_descriptor_layout);

			self.gradient_pipline_layout = self.device.createPipelineLayout(compute_layout_info);

			auto comp_shader_module = Utils::LoadShaderModule(self.device, "Shaders\\spirv\\GradientColor.comp.glsl.spv");

			auto comp_shader_stage_info = vk::PipelineShaderStageCreateInfo{}
				.setModule(comp_shader_module)
				.setStage(vk::ShaderStageFlagBits::eCompute)
				.setPName("main");

			auto comp_pipeline_info = vk::ComputePipelineCreateInfo{}
				.setStage(comp_shader_stage_info)
				.setLayout(self.gradient_pipline_layout);

			self.gradient_pipline = self.device.createComputePipeline({}, comp_pipeline_info).value;

			self.device.destroyShaderModule(comp_shader_module);

			
			GameVK::ComputeEffect compute_effect{
				.name = "gradient",
				.pipeline = self.gradient_pipline,
				.layout = self.gradient_pipline_layout,
				.data = GameVK::ComputePushConstants{
					.data1 = {0.15f, 0.30f, 0.65f, 0.0f},
					.data2 = {0.85f, 0.70f, 0.55f, 0.0f},
					.data3 = {0.30f, 0.70f, 0.025f, 1.5f},
					.data4 = {self.timer.GetTotalTimeF32(),  0.55f, 0.10f, 1.0f}
				}
			};

			self.compute_effect_list.push_back(compute_effect);

			self.deletion_queue.PushFunction(
				[this, compute_effect]()
				{
					self.device.destroyPipelineLayout(compute_effect.layout);
					self.device.destroyPipeline(compute_effect.pipeline);
				}
			);
		}

		{
			auto push_const_range = vk::PushConstantRange{}
				.setStageFlags(vk::ShaderStageFlagBits::eCompute)
				.setOffset(0)
				.setSize(sizeof(GameVK::ComputePushConstants));

			auto compute_layout_info = vk::PipelineLayoutCreateInfo{}
				.setPushConstantRanges(push_const_range)
				.setSetLayouts(self.draw_image_descriptor_layout);

			self.gradient_pipline_layout = self.device.createPipelineLayout(compute_layout_info);

			auto comp_shader_module = Utils::LoadShaderModule(self.device, "Shaders\\spirv\\Sky.comp.glsl.spv");

			auto comp_shader_stage_info = vk::PipelineShaderStageCreateInfo{}
				.setModule(comp_shader_module)
				.setStage(vk::ShaderStageFlagBits::eCompute)
				.setPName("main");

			auto comp_pipeline_info = vk::ComputePipelineCreateInfo{}
				.setStage(comp_shader_stage_info)
				.setLayout(self.gradient_pipline_layout);

			self.gradient_pipline = self.device.createComputePipeline({}, comp_pipeline_info).value;

			self.device.destroyShaderModule(comp_shader_module);

			GameVK::ComputeEffect compute_effect{
				.name = "sky",
				.pipeline = self.gradient_pipline,
				.layout = self.gradient_pipline_layout,
				.data = GameVK::ComputePushConstants{
					.data1 = {0.15f, 0.30f, 0.65f, 0.0f},
					.data2 = {0.85f, 0.70f, 0.55f, 0.0f},
					.data3 = {0.30f, 0.70f, 0.025f, 1.5f},
					.data4 = {self.timer.GetTotalTimeF32(),  0.55f, 0.10f, 1.0f},
				}
			};

			self.compute_effect_list.push_back(compute_effect);

			self.deletion_queue.PushFunction(
				[this, compute_effect]()
				{
					self.device.destroyPipelineLayout(compute_effect.layout);
					self.device.destroyPipeline(compute_effect.pipeline);
				}
			);
		}
	}

	void Vulkan03Engine::InitializeImgui()
	{
		std::vector<vk::DescriptorPoolSize> pool_sizes = {
			vk::DescriptorPoolSize(vk::DescriptorType::eSampler,				1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eCombinedImageSampler,	1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eSampledImage,			1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eStorageImage,			1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eUniformTexelBuffer,		1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eStorageTexelBuffer,		1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eUniformBuffer,			1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eStorageBuffer,			1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eUniformBufferDynamic,	1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eStorageBufferDynamic,	1000),
			vk::DescriptorPoolSize(vk::DescriptorType::eInputAttachment,		1000)
		};
		
		auto pool_create_info = vk::DescriptorPoolCreateInfo{}
			.setPoolSizes(pool_sizes)
			.setMaxSets(1000)
			.setFlags(vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet);

		auto imgui_pool = self.device.createDescriptorPool(pool_create_info);

		ImGui::CreateContext();
		ImGui_ImplSDL3_InitForVulkan(self.GetWindow().GetHandle());

		auto pipeline_rendering_create_info = vk::PipelineRenderingCreateInfo{}
			.setColorAttachmentCount(1)
			.setColorAttachmentFormats(self.swap_image_format);

		ImGui_ImplVulkan_InitInfo imgui_vk_init_info{
			.ApiVersion				= vk::ApiVersion13,
			.Instance				= self.instance,
			.PhysicalDevice			= self.chosen_gpu,
			.Device					= self.device,
			.QueueFamily			= self.gph_qf_index,
			.Queue					= self.graphics_queue,
			.DescriptorPool			= imgui_pool,
			.MinImageCount			= 3,
			.ImageCount				= 3,
			.PipelineInfoMain = ImGui_ImplVulkan_PipelineInfo{
				.MSAASamples = VK_SAMPLE_COUNT_1_BIT,
				.PipelineRenderingCreateInfo = pipeline_rendering_create_info
			},
			.UseDynamicRendering = true
		};

		ImGui_ImplVulkan_Init(&imgui_vk_init_info);

		self.deletion_queue.PushFunction(
			[this, imgui_pool]()
			{
				ImGui_ImplVulkan_Shutdown();
				ImGui_ImplSDL3_Shutdown();
				ImGui::DestroyContext();

				self.device.destroyDescriptorPool(imgui_pool);
			}
		);
	}

	void Vulkan03Engine::ImmediateSubmit(std::function<void(vk::CommandBuffer)>&& function)
	{
		self.device.resetFences(self.imm_fence);
		self.imm_command_buffer.reset();

		auto cmd = self.imm_command_buffer;

		auto cmd_begin_info = Initializer::CommandBufferBeginInfo(nullptr, vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
		cmd.begin(cmd_begin_info);

		function(cmd);

		cmd.end();

		auto cmd_sumit_info = Initializer::CommandBufferSubmitInfo(cmd);

		auto submit_info = vk::SubmitInfo2{}
		.setCommandBufferInfos(cmd_sumit_info);

		self.graphics_queue.submit2(submit_info);

		auto wait_feance_res = self.device.waitForFences(self.imm_fence, vk::True, std::numeric_limits<u32>::max());
	}

	void Vulkan03Engine::DrawImgui(vk::CommandBuffer cmd, vk::ImageView draw_target)
	{
		auto color_attachment = Initializer::RenderingAttachmentInfo(
			draw_target, nullptr, vk::ImageLayout::eColorAttachmentOptimal);

		auto rendering_info = vk::RenderingInfo{}
			.setColorAttachments(color_attachment)
			.setRenderArea({ {0, 0}, self.swap_image_extent })
			.setViewMask(0)
			.setLayerCount(1);

		cmd.beginRendering(rendering_info);

		ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), cmd);

		cmd.endRendering();
	}

	void Vulkan03Engine::CreateSwapchain(u32vec2 in_extent)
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

		self.swap_image_count = static_cast<u32>(images.size());
		self.swap_image_datas.resize(self.swap_image_count);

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

		//========

		auto window_extent = self.GetWindow().GetExtent();

		auto draw_image_extent = vk::Extent3D{}
			.setWidth(window_extent.x)
			.setHeight(window_extent.y)
			.setDepth(1);

		self.draw_image.format = vk::Format::eR16G16B16A16Sfloat;
		self.draw_image.extent = draw_image_extent;

		vk::ImageUsageFlags draw_image_usage =
			vk::ImageUsageFlagBits::eTransferSrc	|
			vk::ImageUsageFlagBits::eTransferDst	|
			vk::ImageUsageFlagBits::eStorage		|
			vk::ImageUsageFlagBits::eColorAttachment;

		auto res_image_info = Initializer::ImageCreateInfo(
			self.draw_image.format,
			draw_image_usage,
			self.draw_image.extent
		);

		auto allocation_info = vma::AllocationCreateInfo{}
			.setUsage(vma::MemoryUsage::eGpuOnly)
			.setRequiredFlags(vk::MemoryPropertyFlagBits::eDeviceLocal);
		
		auto [res_allocation, res_image] = self.memory_allocator.createImage(res_image_info, allocation_info);
		self.draw_image.allocation	= res_allocation;
		self.draw_image.image		= res_image;

		auto res_view_info = Initializer::ImageViewCreateInfo(
			self.draw_image.format,
			self.draw_image.image,
			vk::ImageAspectFlagBits::eColor
		);

		self.draw_image.view = self.device.createImageView(res_view_info);

		self.deletion_queue.PushFunction(
			[=]()
			{
				self.device.destroyImageView(self.draw_image.view);
				self.memory_allocator.destroyImage(
					self.draw_image.image, self.draw_image.allocation);
			}
		);
	}

	void Vulkan03Engine::DestroySwapchain()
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
