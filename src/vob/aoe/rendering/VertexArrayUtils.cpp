#include <vob/aoe/rendering/VertexArrayUtils.h>

#include <vob/misc/std/container_util.h>


namespace vob::aoegl
{
	GraphicId createVertexArray(
		VertexArrayCreateInfo const& a_createInfo,
		std::span<GraphicId const> a_bindingBuffers,
		GraphicId a_elementBuffer)
	{
		GraphicId id;
		glCreateVertexArrays(1, &id);
		for (auto i = 0; i < mistd::isize(a_createInfo.bindings); ++i)
		{
			auto const& binding = a_createInfo.bindings[i];
			if (a_bindingBuffers[i] != k_invalidId)
			{
				glVertexArrayVertexBuffer(
					id, binding.bindingIndex, a_bindingBuffers[i], binding.offset, binding.stride);
			}
			if (binding.divisor != 0)
			{
				glVertexArrayBindingDivisor(id, binding.bindingIndex, binding.divisor);
			}
		}

		for (auto const& attribute : a_createInfo.attributes)
		{
			glEnableVertexArrayAttrib(id, attribute.location);
			if (attribute.isInteger)
			{
				glVertexArrayAttribIFormat(
					id, attribute.location, attribute.componentCount, attribute.type, attribute.offset);
			}
			else
			{
				glVertexArrayAttribFormat(
					id,
					attribute.location,
					attribute.componentCount,
					attribute.type,
					attribute.isNormalized ? GL_TRUE : GL_FALSE,
					attribute.offset);
			}
			glVertexArrayAttribBinding(id, attribute.location, attribute.bindingIndex);
		}

		if (a_elementBuffer != k_invalidId)
		{
			glVertexArrayElementBuffer(id, a_elementBuffer);
		}

		return id;
	}
}
