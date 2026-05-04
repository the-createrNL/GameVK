module;

#include <Common/GameVK.Common.h>

export module GameVK.Engine01:Self;

import GameVK.Common;
import GameVK.Window;
import GameVK.Timer;

namespace GameVK
{
	struct FrameData
	{
		vk::CommandPool		command_pool;
		vk::CommandBuffer	main_command_buffer;
		vk::Semaphore		swap_semaphore;
		vk::Semaphore		render_semaphore;
		vk::Fence			render_fence;
	};

	class Vulkan01Engine_Self
	{
	public: // Window
		WindowConfig window_config = {
			.title = "GameVK Engine",
			.width = 900,
			.height = 600
		};
		WindowHandler window_handler;

	public: // Timer
		Timer timer;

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
		vk::Format					swap_image_format;
		std::vector<vk::Image>		swap_images;
		std::vector<vk::ImageView>	swap_image_views;
		vk::Extent2D				swap_image_extent;

	public: // Command
		FrameData	frames[GameVK::FRAME_OVERLAP];
		vk::Queue	graphics_queue		= nullptr;
		u32			gph_qf_index		= 0;

	public:
		WindowHandler& GetWindow();
		FrameData& GetCurrentFrame();
	};
}
