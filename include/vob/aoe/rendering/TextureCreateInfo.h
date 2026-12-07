#pragma once

#include <vob/aoe/rendering/GraphicTypes.h>

#include <glm/glm.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>


namespace vob::aoegl
{
	struct TextureCreateInfo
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
		bool generateMipmaps = false;
		GraphicEnum minFilter = GL_LINEAR;
		GraphicEnum magFilter = GL_LINEAR;
		std::optional<float> maxAnisotropy;
		std::array<GraphicInt, 4> swizzle = { GL_RED, GL_GREEN, GL_BLUE, GL_ALPHA };
	};
}
