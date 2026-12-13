#pragma once

#include <vob/aoe/engine/game.h>

#include <vob/misc/coroutine/resume_queue.h>
#include <vob/misc/coroutine/task.h>

#include <memory>


namespace vob::aoelo
{
	struct WorldLoadContext
	{
		misco::task<std::shared_ptr<aoeng::IWorld>> rootTask;
		std::unique_ptr<misco::resume_queue> queue = std::make_unique<misco::resume_queue>();
	};
}
