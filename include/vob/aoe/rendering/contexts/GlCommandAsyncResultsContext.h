#pragma once

#include "vob/aoe/rendering/GraphicTypes.h"
#include "vob/aoe/rendering/commands/GlCommand.h"

#include <vob/misc/coroutine/async_value.h>

#include <deque>
#include <memory>


namespace vob::aoegl
{
	struct GlCommandAsyncResultsContext
	{
		GlCommandId nextAppliedId{ 0 };
		std::deque<std::shared_ptr<misco::async_value<GraphicId>>> pendingResults;
	};
}
