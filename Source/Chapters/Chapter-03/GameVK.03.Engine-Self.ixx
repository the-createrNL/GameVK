module;

#include <Common/GameVK.Common.h>

export module GameVK.Engine03:Self;

import GameVK.Common;
import GameVK.Window;
import GameVK.Timer;
import GameVK.VulkanTools;

namespace GameVK
{
	class Vulkan03Engine_Self
	{
	public: // Window
		WindowConfig window_config = {
			.title = "GameVK Engine",
			.width = 1200,
			.height = 900
		};
		WindowHandler window_handler;

	public: // Timer
		Timer timer;

	public:
		DeletionQueue deletion_queue;

	public: // Engine
		bool	use_val_layers	= GAMEVK_DEBUG_MODE;
		bool	is_initialized	= false;
		u32		frame_number	= 0;
		bool	stop_rendering	= false;

	public: // Vulkan Instance Objects
		vk::Instance					instance			= nullptr;
		vk::DebugUtilsMessengerEXT		debug_messenger		= nullptr;
		vk::SurfaceKHR					surface				= nullptr;
		

	public: // Vulkan Device Objects
		vk::Device						device				= nullptr; 
		vk::PhysicalDevice				chosen_gpu			= nullptr;
		vk::SwapchainKHR				swapchain			= nullptr;

	public: // Swapchain data
		u32							swap_image_count;
		vk::Format					swap_image_format;
		std::vector<vk::Image>		swap_images;
		std::vector<vk::ImageView>	swap_image_views;
		std::vector<SwapImageData>	swap_image_datas;
		vk::Extent2D				swap_image_extent;

	public: // Command
		FrameData	frames[GameVK::FRAME_OVERLAP];
		vk::Queue	graphics_queue		= nullptr;
		u32			gph_qf_index		= 0;

	public: // Memory
		vma::Allocator memory_allocator;
		Descriptors::DescriptorAllocator global_descriptor_allocator;

	public: // Draw
		AllocatedImage			draw_image;
		vk::Extent2D			draw_extent;
		vk::DescriptorSet		draw_image_descriptors;
		vk::DescriptorSetLayout draw_image_descriptor_layout;

	public: // Pipeline
		vk::Pipeline		gradient_pipline;
		vk::PipelineLayout	gradient_pipline_layout;

	public:
		vk::Fence			imm_fence;
		vk::CommandBuffer	imm_command_buffer;
		vk::CommandPool		imm_command_pool;

	public:
		std::vector<GameVK::ComputeEffect> compute_effect_list;
		i32 cuurent_compute_effect_index = 1;

	public:
		WindowHandler&	GetWindow();
		FrameData&		GetCurrentFrame();
		SwapImageData&	GetCurrentSwapImageData();
	};
}
