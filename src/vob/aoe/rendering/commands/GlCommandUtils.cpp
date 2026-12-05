#include <vob/aoe/rendering/commands/GlCommandUtils.h>

#include <vob/misc/std/container_util.h>
#include <vob/misc/std/ignorable_assert.h>

#include <iostream>
#include <string_view>
#include <vector>


namespace vob::aoegl
{
	namespace
	{
		GraphicId resolve(GlCommandInput const& a_input, std::span<GraphicId const> a_results)
		{
			if (auto const* commandId = std::get_if<GlCommandId>(&a_input))
			{
				return a_results[static_cast<std::size_t>(*commandId)];
			}

			return std::get<GraphicId>(a_input);
		}

		GlCommandStatus execute(
			CreateBufferCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			[[maybe_unused]] std::span<GraphicId const> a_results,
			[[maybe_unused]] int32_t& io_step,
			GraphicId& io_result)
		{
			glCreateBuffers(1, &io_result);
			glNamedBufferStorage(io_result, a_command.size, a_command.data.get(), a_command.flags);
			return GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			CreateTexture2dCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			[[maybe_unused]] std::span<GraphicId const> a_results,
			int32_t& io_step,
			GraphicId& io_result)
		{
			auto const uploadCount = mistd::isize(a_command.uploads);
			if (io_step == 0)
			{
				glCreateTextures(GL_TEXTURE_2D, 1, &io_result);
				glTextureStorage2D(
					io_result, a_command.levelCount, a_command.internalFormat, a_command.size.x, a_command.size.y);

				glTextureParameteri(io_result, GL_TEXTURE_MIN_FILTER, a_command.minFilter);
				glTextureParameteri(io_result, GL_TEXTURE_MAG_FILTER, a_command.magFilter);
				if (a_command.maxAnisotropy.has_value())
				{
					glTextureParameterf(io_result, GL_TEXTURE_MAX_ANISOTROPY, *a_command.maxAnisotropy);
				}
				glTextureParameteri(io_result, GL_TEXTURE_SWIZZLE_R, a_command.swizzle[0]);
				glTextureParameteri(io_result, GL_TEXTURE_SWIZZLE_G, a_command.swizzle[1]);
				glTextureParameteri(io_result, GL_TEXTURE_SWIZZLE_B, a_command.swizzle[2]);
				glTextureParameteri(io_result, GL_TEXTURE_SWIZZLE_A, a_command.swizzle[3]);
			}
			else if (io_step <= uploadCount)
			{
				auto const& upload = a_command.uploads[io_step - 1];
				auto const* const data = static_cast<std::byte const*>(a_command.data.get()) + upload.dataOffset;
				if (upload.uploadFormat == 0)
				{
					glCompressedTextureSubImage2D(
						io_result,
						upload.level,
						0,
						0,
						upload.size.x,
						upload.size.y,
						a_command.internalFormat,
						upload.dataSize,
						data);
				}
				else
				{
					glTextureSubImage2D(
						io_result,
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
			else
			{
				glGenerateTextureMipmap(io_result);
			}

			++io_step;
			auto const stepCount = 1 + uploadCount + (a_command.generateMipmaps ? 1 : 0);
			return io_step < stepCount ? GlCommandStatus::Pending : GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			CreateVertexArrayCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			std::span<GraphicId const> a_results,
			[[maybe_unused]] int32_t& io_step,
			GraphicId& io_result)
		{
			glCreateVertexArrays(1, &io_result);
			for (auto const& binding : a_command.bindings)
			{
				if (binding.buffer.has_value())
				{
					glVertexArrayVertexBuffer(
						io_result,
						binding.bindingIndex,
						resolve(*binding.buffer, a_results),
						binding.offset,
						binding.stride);
				}
				if (binding.divisor != 0)
				{
					glVertexArrayBindingDivisor(io_result, binding.bindingIndex, binding.divisor);
				}
			}

			for (auto const& attribute : a_command.attributes)
			{
				glEnableVertexArrayAttrib(io_result, attribute.location);
				if (attribute.isInteger)
				{
					glVertexArrayAttribIFormat(
						io_result, attribute.location, attribute.componentCount, attribute.type, attribute.offset);
				}
				else
				{
					glVertexArrayAttribFormat(
						io_result,
						attribute.location,
						attribute.componentCount,
						attribute.type,
						attribute.isNormalized ? GL_TRUE : GL_FALSE,
						attribute.offset);
				}
				glVertexArrayAttribBinding(io_result, attribute.location, attribute.bindingIndex);
			}

			if (a_command.elementBuffer.has_value())
			{
				glVertexArrayElementBuffer(io_result, resolve(*a_command.elementBuffer, a_results));
			}

			return GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			CreateProgramCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			[[maybe_unused]] std::span<GraphicId const> a_results,
			[[maybe_unused]] int32_t& io_step,
			GraphicId& io_result)
		{
			auto shaders = std::vector<GraphicId>{};
			shaders.reserve(a_command.stages.size());
			for (auto const& stage : a_command.stages)
			{
				auto const shader = glCreateShader(stage.type);
				auto const* const source = stage.source->data();
				auto const sourceSize = static_cast<GraphicInt>(stage.source->size());
				glShaderSource(shader, 1, &source, &sourceSize);
				glCompileShader(shader);
				shaders.push_back(shader);
			}

			io_result = glCreateProgram();
			for (auto const shader : shaders)
			{
				glAttachShader(io_result, shader);
			}
			glLinkProgram(io_result);
			for (auto const shader : shaders)
			{
				glDetachShader(io_result, shader);
				glDeleteShader(shader);
			}

			return GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			AwaitProgramCommand const& a_command,
			GpuInfo const& a_gpuInfo,
			std::span<GraphicId const> a_results,
			[[maybe_unused]] int32_t& io_step,
			GraphicId& io_result)
		{
			auto const program = resolve(a_command.program, a_results);
			if (a_gpuInfo.hasParallelShaderCompile)
			{
				auto isCompleted = GraphicInt{ GL_FALSE };
				glGetProgramiv(program, GL_COMPLETION_STATUS_KHR, &isCompleted);
				if (isCompleted != GL_TRUE)
				{
					return GlCommandStatus::Pending;
				}
			}

			auto linkStatus = GraphicInt{ GL_FALSE };
			glGetProgramiv(program, GL_LINK_STATUS, &linkStatus);
			if (linkStatus != GL_TRUE)
			{
#if !defined(NDEBUG) || defined(AOEGL_DEBUG)
				auto errorLogLength = GraphicInt{ 0 };
				glGetProgramiv(program, GL_INFO_LOG_LENGTH, &errorLogLength);
				auto rawErrorLog = std::vector<char>(static_cast<std::size_t>(errorLogLength));
				glGetProgramInfoLog(program, errorLogLength, &errorLogLength, rawErrorLog.data());
				std::cerr << std::string_view{ rawErrorLog.data(), rawErrorLog.size() } << std::endl;
#endif
				ignorable_assert(false && "Program linking failed.");
				io_result = k_invalidId;
				return GlCommandStatus::Done;
			}

			io_result = program;
			return GlCommandStatus::Done;
		}
	}

	GlCommandStatus executeGlCommand(
		GlCommand const& a_command,
		GpuInfo const& a_gpuInfo,
		std::span<GraphicId const> a_results,
		int32_t& io_step,
		GraphicId& io_result)
	{
		return std::visit(
			[&](auto const& a_typedCommand)
			{ return execute(a_typedCommand, a_gpuInfo, a_results, io_step, io_result); },
			a_command);
	}
}
