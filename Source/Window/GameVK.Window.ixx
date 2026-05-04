module;

#include <Common/GameVK.Common.h>

export module GameVK.Window;

import GameVK.Common;

namespace GameVK
{
	export struct WindowConfig {
		const char* title = "title";
		uint32_t width = 900;
		uint32_t height = 600;
	};

	export class WindowHandler
	{
	public:
		WindowHandler();
		~WindowHandler();

	public:
		bool Init();
		bool InitWithConfig(const WindowConfig& prm_config);
		bool Event(SDL_Event& event);
		bool Quit();

	public:
		std::vector<const char*> GetInstanceExtensions();
		const char* const* GetPPInstanceExtensions(glm::u32& out_count);
		u32vec2 GetExtent();
		SDL_Window* GetHandle();

	private:
		bool is_initialized = false;
		SDL_Window* p_sdl_window;
		glm::u32vec2 window_dimation;
	};
}
