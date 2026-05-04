module;

#include <Common/GameVK.Common.h>

module GameVK.Window;

namespace GameVK
{
	WindowHandler::WindowHandler()
	{

	}

	WindowHandler::~WindowHandler()
	{
	
	}

	bool WindowHandler::Init()
	{
		if (this->is_initialized) return true;

		WindowConfig config{
			.title = "title",
			.width = 900,
			.height = 600
		};

		return this->InitWithConfig(config);
	}

	bool WindowHandler::InitWithConfig(const WindowConfig& prm_config)
	{
		if (this->is_initialized) return true;

		// J'avais oublier de fere ces 2 ligne!
		// Donc a chaque foit GetExtent retounait 0x0!
		this->window_dimation.x = prm_config.width;
		this->window_dimation.y = prm_config.height;

		this->p_sdl_window = SDL_CreateWindow(
			prm_config.title,
			prm_config.width,
			prm_config.height,
			SDL_WINDOW_RESIZABLE | SDL_WINDOW_VULKAN
		);

		this->is_initialized = true;
		return true;
	}

	bool WindowHandler::Event(SDL_Event& event)
	{
		if (event.type == SDL_EVENT_WINDOW_RESIZED)
		{
			this->window_dimation.x = event.window.data1;
			this->window_dimation.y = event.window.data2;
		}

		return true;
	}

	bool WindowHandler::Quit()
	{
		SDL_DestroyWindow(this->p_sdl_window);

		return true;
	}

	std::vector<const char*> WindowHandler::GetInstanceExtensions()
	{
		glm::u32 instance_extension_count;
		const char* const* instance_extensions =
			SDL_Vulkan_GetInstanceExtensions(&instance_extension_count);

		return { instance_extensions, instance_extensions + instance_extension_count };
	}

	const char* const* WindowHandler::GetPPInstanceExtensions(glm::u32& out_count)
	{
		glm::u32 instance_extension_count;
		const char* const* instance_extensions =
			SDL_Vulkan_GetInstanceExtensions(&instance_extension_count);

		out_count = instance_extension_count;
		return instance_extensions;
	}

	u32vec2 WindowHandler::GetExtent()
	{
		return this->window_dimation;
	}

	SDL_Window* WindowHandler::GetHandle()
	{
		return this->p_sdl_window;
	}
}
