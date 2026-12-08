#include <vob/aoe/rendering/BufferUtils.h>


namespace vob::aoegl
{
	GraphicId createBuffer(BufferCreateInfo const& a_createInfo, void const* a_data)
	{
		GraphicId id;
		glCreateBuffers(1, &id);
		glNamedBufferStorage(id, a_createInfo.size, a_data, a_createInfo.flags);
		return id;
	}
}
