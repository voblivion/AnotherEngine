#pragma once

#include "vob/aoe/rendering/async/GlCommandReceipt.h"
#include "vob/aoe/rendering/commands/GlCommand.h"
#include "vob/aoe/rendering/contexts/GlCommandAsyncResultsContext.h"
#include "vob/aoe/rendering/contexts/GlCommandPostingContext.h"


namespace vob::aoegl
{
	GlCommandReceipt postGlCommand(
		GlCommandPostingContext& o_glCommandPostingCtx,
		GlCommandAsyncResultsContext& o_glCommandAsyncResultsCtx,
		GlCommand a_command);
}
