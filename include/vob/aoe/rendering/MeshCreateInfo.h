#pragma once

#include <vob/aoe/rendering/BufferCreateInfo.h>
#include <vob/aoe/rendering/VertexArrayCreateInfo.h>


namespace vob::aoegl
{
	struct MeshCreateInfo
	{
		BufferCreateInfo vertexBuffer;
		BufferCreateInfo indexBuffer;
		VertexArrayCreateInfo vertexArray;
	};
}
