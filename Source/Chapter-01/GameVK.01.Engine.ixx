module;

#include <Common/GameVK.Common.h>

export module GameVK.Engine01;

export import :Self;

import GameVK.Common;
import GameVK.Window;

namespace GameVK
{
	export class Vulkan01Engine final
	{
	private:
		Vulkan01Engine_Self self;

	public:
		Vulkan01Engine();
		~Vulkan01Engine();

		static Vulkan01Engine& Get();

	public:
		void SDL_MAIN_CALL Initialize();
		bool SDL_MAIN_CALL ProcessEvent(SDL_Event& event);
		void SDL_MAIN_CALL Update();
		void SDL_MAIN_CALL Quit();

	private:
		void InitializeWindowHandler();

	private:
		void Iterate();
		void Draw();
		void CleanUp();

	private:
		void InitiatizeVulkan();
		void InitiatizeSwapchain();
		void InitiatizeCommands();
		void InitiatizeSyncStructures();

	private:
		void CreateSwapchain(u32vec2 in_extent);
		void DestroySwapchain();
	};
}
