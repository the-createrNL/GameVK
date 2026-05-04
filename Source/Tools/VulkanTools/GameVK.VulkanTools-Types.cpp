module;

#include <Common/GameVK.Common.h>

module GameVK.VulkanTools:Types;

import GameVK.Common;

namespace GameVK
{
	void DeletionQueue::PushFunction(std::function<void()>&& in_func)
	{
		this->deletors.push_back(std::move(in_func));
	}

	void DeletionQueue::ExecuteAll()
	{
		for (auto it = deletors.rbegin(); it != deletors.rend(); it++)
		{
			auto& func = *it;
			func();
		}
	}

	void DeletionQueue::Flush()
	{
		deletors.clear();
	}

	void DeletionQueue::ExecuteAllAndFlush()
	{
		this->ExecuteAll();
		this->Flush();
	}
}
