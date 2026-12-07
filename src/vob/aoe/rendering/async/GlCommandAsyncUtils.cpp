#include "vob/aoe/rendering/async/GlCommandAsyncUtils.h"

#include <memory>
#include <utility>


namespace vob::aoegl
{
	GlCommandReceipt postGlCommand(
		GlCommandPostingContext& o_glCommandPostingCtx,
		GlCommandAsyncResultsContext& o_glCommandAsyncResultsCtx,
		GlCommand a_command)
	{
		auto const id = GlCommandId{ o_glCommandPostingCtx.postedCommandCount++ };
		o_glCommandPostingCtx.commands.push_back(std::move(a_command));

		auto result = std::make_shared<misco::async_value<GraphicId>>();
		o_glCommandAsyncResultsCtx.pendingResults.push_back(result);
		return GlCommandReceipt{ id, std::move(result) };
	}
}
