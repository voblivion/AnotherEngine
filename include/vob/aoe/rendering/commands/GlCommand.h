#pragma once

#include <vob/aoe/rendering/GraphicTypes.h>
#include <vob/aoe/rendering/ProgramCreateInfo.h>
#include <vob/aoe/rendering/TextureCreateInfo.h>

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
		GLsizeiptr size = 0;
		std::shared_ptr<void const> data;
		GLbitfield flags = 0;
	};

	struct CreateTexture2dCommand
	{
		TextureCreateInfo createInfo;
		std::shared_ptr<void const> data;
	};

	struct CreateVertexArrayCommand
	{
		struct Binding
		{
			GraphicIndex bindingIndex = 0;
			std::optional<GlCommandInput> buffer;
			GLintptr offset = 0;
			GraphicSize stride = 0;
			GraphicIndex divisor = 0;
		};

		struct Attribute
		{
			GraphicIndex location = 0;
			GraphicIndex bindingIndex = 0;
			GraphicInt componentCount = 0;
			GraphicEnum type = GL_FLOAT;
			bool isNormalized = false;
			bool isInteger = false;
			GraphicIndex offset = 0;
		};

		std::vector<Binding> bindings;
		std::vector<Attribute> attributes;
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

	using GlCommand = std::variant<
		CreateBufferCommand,
		CreateTexture2dCommand,
		CreateVertexArrayCommand,
		CreateProgramCommand,
		AwaitProgramCommand,
		ReleaseResultsCommand>;
}
