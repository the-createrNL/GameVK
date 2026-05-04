module;

#include <Common/GameVK.Common.h>

module GameVK.Engine:Self;

import GameVK.Common;
import GameVK.Window;

namespace GameVK
{
	WindowHandler& VulkanEngine_Self::GetWindow()
	{
		return window_handler;
	}
}
