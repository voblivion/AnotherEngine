#pragma once

#include <vob/aoe/rendering/GraphicTypes.h>
#include <vob/aoe/rendering/VertexArrayCreateInfo.h>

#include <span>


namespace vob::aoegl
{
	GraphicId createVertexArray(
		VertexArrayCreateInfo const& a_createInfo,
		std::span<GraphicId const> a_bindingBuffers,
		GraphicId a_elementBuffer);
}
