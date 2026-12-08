#pragma once

#include <vob/aoe/rendering/BufferCreateInfo.h>
#include <vob/aoe/rendering/GraphicTypes.h>


namespace vob::aoegl
{
	GraphicId createBuffer(BufferCreateInfo const& a_createInfo, void const* a_data);
}
