#pragma once

#include "vob/aoe/rendering/GraphicTypes.h"
#include "vob/aoe/rendering/commands/GlCommand.h"

#include <cstdint>
#include <deque>
#include <optional>


namespace vob::aoegl
{
	struct GlCommandExecutionStateContext
	{
		std::deque<GlCommand> commands;
		int32_t frontStep = 0;
		GraphicId frontResult = k_invalidId;
		GlCommandId firstResultId{ 0 };
		std::deque<std::optional<GraphicId>> results;
	};
}
