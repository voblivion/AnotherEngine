#pragma once

#include <vob/aoe/rendering/GpuInfo.h>
#include <vob/aoe/rendering/GraphicTypes.h>
#include <vob/aoe/rendering/commands/GlCommand.h>
#include <vob/aoe/rendering/contexts/GlCommandResultsContext.h>

#include <cstdint>


namespace vob::aoegl
{
	enum class GlCommandStatus
	{
		Done,
		InProgress,
		Waiting
	};

	GlCommandStatus executeGlCommand(
		GlCommand const& a_command,
		GpuInfo const& a_gpuInfo,
		GlCommandResultsContext& o_glCommandResultsCtx,
		int32_t& o_step,
		GraphicId& o_result);
}
