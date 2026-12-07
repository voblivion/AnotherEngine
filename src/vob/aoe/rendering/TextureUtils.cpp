#include <vob/aoe/rendering/TextureUtils.h>

#include <vob/aoe/debug/Check.h>

#include <vob/misc/std/container_util.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>


namespace vob::aoegl
{
	namespace
	{
		struct ImageFormatInfo
		{
			GraphicEnum linearFormat;
			GraphicEnum srgbFormat;
			GraphicEnum uploadFormat;
		};

		constexpr auto k_imageFormatInfos = std::array{
			ImageFormatInfo{GL_R8, 0, GL_RED},
			ImageFormatInfo{GL_RG8, 0, GL_RG},
			ImageFormatInfo{GL_RGB8, GL_SRGB8, GL_RGB},
			ImageFormatInfo{GL_RGBA8, GL_SRGB8_ALPHA8, GL_RGBA},
			ImageFormatInfo{GL_COMPRESSED_RGB_S3TC_DXT1_EXT, GL_COMPRESSED_SRGB_S3TC_DXT1_EXT, 0},
			ImageFormatInfo{GL_COMPRESSED_RGBA_S3TC_DXT1_EXT, GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT1_EXT, 0},
			ImageFormatInfo{GL_COMPRESSED_RED_RGTC1, 0, 0},
			ImageFormatInfo{GL_COMPRESSED_RG_RGTC2, 0, 0},
			ImageFormatInfo{GL_COMPRESSED_RGB_BPTC_UNSIGNED_FLOAT, 0, 0},
			ImageFormatInfo{GL_COMPRESSED_RGBA_BPTC_UNORM, GL_COMPRESSED_SRGB_ALPHA_BPTC_UNORM, 0}};

		GraphicInt toGraphicSwizzle(TextureSettings::Swizzle a_swizzle)
		{
			constexpr auto k_swizzles = std::array<GraphicInt, 6>{ GL_RED, GL_GREEN, GL_BLUE, GL_ALPHA, GL_ZERO, GL_ONE };
			return k_swizzles[static_cast<size_t>(a_swizzle)];
		}
	}

	std::optional<TextureCreateInfo> makeTextureCreateInfo(
		ImageData const& a_image, TextureSettings const& a_settings, float a_maxAnisotropy)
	{
		if (!VOB_AOE_CHECK_LOG(
				a_settings.samplerType == TextureSettings::SamplerType::Simple,
				"Only simple textures are supported for now."))
		{
			return {};
		}

		if (!VOB_AOE_CHECK_LOG(!a_image.levels.empty(), "Image has no level."))
		{
			return {};
		}

		auto const& baseLevel = a_image.levels.front();
		if (!VOB_AOE_CHECK_LOG(baseLevel.size.x > 0 && baseLevel.size.y > 0, "Empty image."))
		{
			return {};
		}

		auto const& formatInfo = k_imageFormatInfos[static_cast<size_t>(a_image.format)];

		VOB_AOE_CHECK_LOG(
			!a_image.colorSpace.has_value() || *a_image.colorSpace == a_settings.colorSpace,
			"Image color space disagrees with texture settings, using the image's.");
		auto const colorSpace = a_image.colorSpace.value_or(a_settings.colorSpace);
		auto const useSrgb = colorSpace == TextureSettings::ColorSpace::Srgb;
		if (!VOB_AOE_CHECK_LOG(!useSrgb || formatInfo.srgbFormat != 0, "Image format has no srgb variant."))
		{
			return {};
		}

		auto const width = static_cast<int32_t>(baseLevel.size.x);
		auto const height = static_cast<int32_t>(baseLevel.size.y);
		auto const internalFormat = useSrgb ? formatInfo.srgbFormat : formatInfo.linearFormat;

		auto const isCompressed = formatInfo.uploadFormat == 0;
		auto const imageLevelCount = static_cast<int32_t>(a_image.levels.size());
		auto const generateMips = !isCompressed && imageLevelCount == 1;
		auto const mipLevels =
			generateMips ? static_cast<int32_t>(std::floor(std::log2(std::max(width, height)))) + 1 : imageLevelCount;

		auto createInfo = TextureCreateInfo{};
		createInfo.internalFormat = internalFormat;
		createInfo.size = glm::ivec2{ width, height };
		createInfo.levelCount = mipLevels;
		createInfo.uploads.reserve(a_image.levels.size());
		for (auto i = 0; i < imageLevelCount; ++i)
		{
			auto const& level = a_image.levels[i];
			createInfo.uploads.push_back(TextureCreateInfo::Upload{
				.level = i,
				.size = glm::ivec2{ static_cast<int32_t>(level.size.x), static_cast<int32_t>(level.size.y) },
				.dataOffset = level.dataOffset,
				.dataSize = static_cast<GraphicSize>(level.dataSize),
				.uploadFormat = formatInfo.uploadFormat,
				.uploadType = GL_UNSIGNED_BYTE });
		}
		createInfo.generateMipmaps = generateMips;
		createInfo.minFilter = mipLevels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR;
		createInfo.magFilter = GL_LINEAR;
		if (mipLevels > 1)
		{
			createInfo.maxAnisotropy = a_maxAnisotropy;
		}
		for (auto i = 0; i < 4; ++i)
		{
			createInfo.swizzle[i] = toGraphicSwizzle(a_settings.swizzle[i]);
		}
		return createInfo;
	}

	TextureCreateInfo makeSolidColorTextureCreateInfo()
	{
		auto createInfo = TextureCreateInfo{};
		createInfo.internalFormat = GL_RGBA8;
		createInfo.size = glm::ivec2{ 1, 1 };
		createInfo.levelCount = 1;
		createInfo.uploads.push_back(TextureCreateInfo::Upload{
			.level = 0,
			.size = glm::ivec2{ 1, 1 },
			.dataOffset = 0,
			.dataSize = 4,
			.uploadFormat = GL_RGBA,
			.uploadType = GL_UNSIGNED_BYTE });
		createInfo.minFilter = GL_NEAREST;
		createInfo.magFilter = GL_NEAREST;
		return createInfo;
	}

	std::array<uint8_t, 4> toSolidColorPixel(glm::vec4 const& a_color)
	{
		auto const toUnorm8 = [](float a_value)
		{
			return static_cast<uint8_t>(std::lround(std::clamp(a_value, 0.0f, 1.0f) * 255.0f));
		};
		return std::array{toUnorm8(a_color.r), toUnorm8(a_color.g), toUnorm8(a_color.b), toUnorm8(a_color.a)};
	}

	GraphicId createTextureStorage(TextureCreateInfo const& a_createInfo)
	{
		GraphicId id;
		glCreateTextures(GL_TEXTURE_2D, 1, &id);
		glTextureStorage2D(
			id, a_createInfo.levelCount, a_createInfo.internalFormat, a_createInfo.size.x, a_createInfo.size.y);

		glTextureParameteri(id, GL_TEXTURE_MIN_FILTER, a_createInfo.minFilter);
		glTextureParameteri(id, GL_TEXTURE_MAG_FILTER, a_createInfo.magFilter);
		if (a_createInfo.maxAnisotropy.has_value())
		{
			glTextureParameterf(id, GL_TEXTURE_MAX_ANISOTROPY, *a_createInfo.maxAnisotropy);
		}
		glTextureParameteri(id, GL_TEXTURE_SWIZZLE_R, a_createInfo.swizzle[0]);
		glTextureParameteri(id, GL_TEXTURE_SWIZZLE_G, a_createInfo.swizzle[1]);
		glTextureParameteri(id, GL_TEXTURE_SWIZZLE_B, a_createInfo.swizzle[2]);
		glTextureParameteri(id, GL_TEXTURE_SWIZZLE_A, a_createInfo.swizzle[3]);
		return id;
	}

	void uploadTextureLevel(
		GraphicId a_texture, TextureCreateInfo const& a_createInfo, int32_t a_uploadIndex, void const* a_data)
	{
		auto const& upload = a_createInfo.uploads[a_uploadIndex];
		auto const* const data = static_cast<std::byte const*>(a_data) + upload.dataOffset;
		if (upload.uploadFormat == 0)
		{
			glCompressedTextureSubImage2D(
				a_texture,
				upload.level,
				0,
				0,
				upload.size.x,
				upload.size.y,
				a_createInfo.internalFormat,
				upload.dataSize,
				data);
		}
		else
		{
			glTextureSubImage2D(
				a_texture,
				upload.level,
				0,
				0,
				upload.size.x,
				upload.size.y,
				upload.uploadFormat,
				upload.uploadType,
				data);
		}
	}

	void generateTextureMipmaps(GraphicId a_texture)
	{
		glGenerateTextureMipmap(a_texture);
	}

	GpuTexture createTexture(
		GpuDeleteQueue& a_deleteQueue,
		ImageData const& a_image,
		TextureSettings const& a_settings,
		float a_maxAnisotropy)
	{
		auto const createInfo = makeTextureCreateInfo(a_image, a_settings, a_maxAnisotropy);
		if (!createInfo.has_value())
		{
			return {};
		}

		auto const id = createTextureStorage(*createInfo);
		for (auto i = 0; i < mistd::isize(createInfo->uploads); ++i)
		{
			uploadTextureLevel(id, *createInfo, i, a_image.data.data());
		}

		if (createInfo->generateMipmaps)
		{
			generateTextureMipmaps(id);
		}

		return GpuTexture{a_deleteQueue, id};
	}

	GpuTexture createSolidColorTexture(GpuDeleteQueue& a_deleteQueue, glm::vec4 const& a_color)
	{
		auto const pixel = toSolidColorPixel(a_color);

		auto const createInfo = makeSolidColorTextureCreateInfo();
		auto const id = createTextureStorage(createInfo);
		uploadTextureLevel(id, createInfo, 0, pixel.data());

		return GpuTexture{a_deleteQueue, id};
	}
}
