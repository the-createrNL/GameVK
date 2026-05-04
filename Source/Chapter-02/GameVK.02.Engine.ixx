module;

#include <Common/GameVK.Common.h>

export module GameVK.Engine02;

export import :Self;

import GameVK.Common;
import GameVK.Window;

namespace GameVK
{
	export class Vulkan02Engine final
	{
	private:
		Vulkan02Engine_Self self;

	public:
		Vulkan02Engine();
		~Vulkan02Engine();

		static Vulkan02Engine& Get();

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
		void InitializeDescriptors();
		void InitializePipeline();
		void InitializeImgui();

	public:
		void DrawBackground(DrawBackgroundParamInfo param);
		void InitializePipelineBackground();
		void ImmediateSubmit(std::function<void(vk::CommandBuffer)>&& function);
		void DrawImgui(vk::CommandBuffer cmd, vk::ImageView draw_target);

	private:
		void CreateSwapchain(u32vec2 in_extent);
		void DestroySwapchain();
	};
}
