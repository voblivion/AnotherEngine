#pragma once

#include <vob/aoe/rendering/GpuInfo.h>
#include <vob/aoe/rendering/GraphicTypes.h>
#include <vob/aoe/rendering/commands/GlCommand.h>

#include <cstdint>
#include <span>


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
		std::span<GraphicId const> a_results,
		int32_t& o_step,
		GraphicId& o_result);
}
