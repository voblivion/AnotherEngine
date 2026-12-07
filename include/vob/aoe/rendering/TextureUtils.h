#pragma once

#include <vob/aoe/api.h>

#include <vob/aoe/rendering/data/ImageData.h>
#include <vob/aoe/rendering/resources/GpuResource.h>
#include <vob/aoe/rendering/TextureCreateInfo.h>
#include <vob/aoe/rendering/TextureSettings.h>

#include <glm/glm.hpp>

#include <array>
#include <cstdint>
#include <optional>


namespace vob::aoegl
{
	// TODO: maxAnisotropy should be a sampler parameter instead of a texture parameter
	std::optional<TextureCreateInfo> makeTextureCreateInfo(
		ImageData const& a_image, TextureSettings const& a_settings, float a_maxAnisotropy);

	TextureCreateInfo makeSolidColorTextureCreateInfo();

	std::array<uint8_t, 4> toSolidColorPixel(glm::vec4 const& a_color);

	GraphicId createTextureStorage(TextureCreateInfo const& a_createInfo);

	void uploadTextureLevel(
		GraphicId a_texture, TextureCreateInfo const& a_createInfo, int32_t a_uploadIndex, void const* a_data);

	void generateTextureMipmaps(GraphicId a_texture);

	GpuTexture createTexture(
		GpuDeleteQueue& a_deleteQueue,
		ImageData const& a_image,
		TextureSettings const& a_settings,
		float a_maxAnisotropy);

	GpuTexture createSolidColorTexture(GpuDeleteQueue& a_deleteQueue, glm::vec4 const& a_color);
}
