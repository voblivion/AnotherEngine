#pragma once

#include <vob/aoe/rendering/BufferCreateInfo.h>
#include <vob/aoe/rendering/GraphicTypes.h>
#include <vob/aoe/rendering/ProgramCreateInfo.h>
#include <vob/aoe/rendering/TextureCreateInfo.h>
#include <vob/aoe/rendering/VertexArrayCreateInfo.h>

#include <cstdint>
#include <memory>
#include <optional>
#include <variant>
#include <vector>


namespace vob::aoegl
{
	enum class GlCommandId : int64_t
	{
	};

	using GlCommandInput = std::variant<GlCommandId, GraphicId>;

	struct CreateBufferCommand
	{
		BufferCreateInfo createInfo;
		std::shared_ptr<void const> data;
	};

	struct CreateTexture2dCommand
	{
		TextureCreateInfo createInfo;
		std::shared_ptr<void const> data;
	};

	struct CreateVertexArrayCommand
	{
		VertexArrayCreateInfo createInfo;
		std::vector<std::optional<GlCommandInput>> bindingBuffers;
		std::optional<GlCommandInput> elementBuffer;
	};

	struct CreateProgramCommand
	{
		ProgramCreateInfo createInfo;
	};

	struct AwaitProgramCommand
	{
		GlCommandInput program;
	};

	struct ReleaseResultsCommand
	{
		std::vector<GlCommandId> ids;
	};

	struct GlCommandResult
	{
		std::optional<GraphicId> value;
	};

	using GlCommand = std::variant<
		CreateBufferCommand,
		CreateTexture2dCommand,
		CreateVertexArrayCommand,
		CreateProgramCommand,
		AwaitProgramCommand,
		ReleaseResultsCommand>;
}
