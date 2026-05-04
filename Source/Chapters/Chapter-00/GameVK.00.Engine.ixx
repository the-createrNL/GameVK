module;

#include <Common/GameVK.Common.h>

export module GameVK.Engine;

export import :Self;

import GameVK.Common;
import GameVK.Window;

namespace GameVK
{
	export class VulkanEngine final
	{
	private:
		VulkanEngine_Self self;

	public:
		VulkanEngine();
		~VulkanEngine();

		static VulkanEngine& Get();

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
	};
}
