module;

#include <Common/GameVK.Common.h>

export module GameVK.Engine:Self;

import GameVK.Common;
import GameVK.Window;
import GameVK.Timer;

namespace GameVK
{
	class VulkanEngine_Self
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

		bool	is_initialized	= false;
		u32		frame_number	= 2;
		bool	stop_rendering	= false;

	public: // Vulkan
		vk::raii::Context				context				= {};
		vk::raii::Instance				instance			= nullptr;
		vk::raii::PhysicalDevice		physical_device		= nullptr;
		vk::raii::Device				logical_device		= nullptr;

	public:
		WindowHandler& GetWindow();
	};
}
