module;

#include <Common/GameVK.Common.h>

module GameVK.Engine;

import GameVK.Common;
import GameVK.Window;
import GameVK.VulkanTools;

namespace GameVK
{
	VulkanEngine::VulkanEngine()
	{
		
	}

	VulkanEngine::~VulkanEngine()
	{
	
	}

	VulkanEngine& VulkanEngine::Get()
	{
		return *loaded_engine;
	}

	void VulkanEngine::Initialize()
	{
		if (loaded_engine == nullptr) throw;

		this->InitializeWindowHandler();
	}

	bool VulkanEngine::ProcessEvent(SDL_Event& event)
	{
		self.GetWindow().Event(event);

		if (event.type == SDL_EVENT_QUIT) return true;

		if (event.type == SDL_EVENT_WINDOW_MINIMIZED) self.stop_rendering = true;
		if (event.type == SDL_EVENT_WINDOW_RESTORED) self.stop_rendering = false;

		return false;
	}

	void VulkanEngine::Update()
	{
		if (self.stop_rendering)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(100));
			return;
		}
		this->Iterate();
		this->Draw();
	}

	void VulkanEngine::Quit()
	{
		if (!self.is_initialized) return;

		self.GetWindow().Quit();
	}

	void VulkanEngine::InitializeWindowHandler()
	{
		self.GetWindow().InitWithConfig(self.window_config);
	}
	
	void VulkanEngine::Iterate()
	{
	
	}

	void VulkanEngine::Draw()
	{
	
	}
}
