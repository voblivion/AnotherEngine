#pragma once

#include <vob/aoe/engine/game.h>

#include <vob/misc/coroutine/resume_queue.h>
#include <vob/misc/coroutine/task.h>

#include <memory>
#include <optional>


namespace vob::aoelo
{
	struct WorldLoadContext
	{
		std::unique_ptr<misco::resume_queue> queue = std::make_unique<misco::resume_queue>();
		std::optional<misco::task<std::shared_ptr<aoeng::IWorld>>> rootTask;
	};
}
