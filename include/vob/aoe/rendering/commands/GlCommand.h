#pragma once

#include <vob/aoe/rendering/GraphicTypes.h>

#include <glm/glm.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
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
		struct Upload
		{
			int32_t level = 0;
			glm::ivec2 size = glm::ivec2{ 0 };
			std::size_t dataOffset = 0;
			GraphicSize dataSize = 0;
			GraphicEnum uploadFormat = 0;
			GraphicEnum uploadType = GL_UNSIGNED_BYTE;
		};

		GraphicEnum internalFormat = 0;
		glm::ivec2 size = glm::ivec2{ 0 };
		int32_t levelCount = 1;
		std::vector<Upload> uploads;
		std::shared_ptr<void const> data;
		bool generateMipmaps = false;
		GraphicEnum minFilter = GL_LINEAR;
		GraphicEnum magFilter = GL_LINEAR;
		std::optional<float> maxAnisotropy;
		std::array<GraphicInt, 4> swizzle = { GL_RED, GL_GREEN, GL_BLUE, GL_ALPHA };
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
		struct Stage
		{
			GraphicEnum type = 0;
			std::shared_ptr<std::string const> source;
		};

		std::vector<Stage> stages;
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
