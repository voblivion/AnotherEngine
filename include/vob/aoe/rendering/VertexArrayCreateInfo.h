#pragma once

#include <vob/aoe/rendering/GraphicTypes.h>

#include <vector>


namespace vob::aoegl
{
	struct VertexArrayCreateInfo
	{
		struct Binding
		{
			GraphicIndex bindingIndex = 0;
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
	};
}
