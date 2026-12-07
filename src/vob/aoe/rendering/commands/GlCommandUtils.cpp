#include <vob/aoe/rendering/commands/GlCommandUtils.h>

#include <vob/aoe/debug/Check.h>

#include <vob/misc/std/container_util.h>
#include <vob/misc/std/ignorable_assert.h>

#include <iostream>
#include <string_view>
#include <vector>


namespace vob::aoegl
{
	namespace
	{
		GraphicId resolve(GlCommandInput const& a_input, GlCommandResultsContext const& a_glCommandResultsCtx)
		{
			if (auto const* commandId = std::get_if<GlCommandId>(&a_input))
			{
				auto const index =
					static_cast<int64_t>(*commandId) - static_cast<int64_t>(a_glCommandResultsCtx.firstId);
				auto const& result = a_glCommandResultsCtx.results[static_cast<std::size_t>(index)];
				VOB_AOE_CHECK_TERMINATE_SLOW(result.has_value(), "GL command input refers to a released result.");
				return *result;
			}

			return std::get<GraphicId>(a_input);
		}

		GlCommandStatus execute(
			CreateBufferCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			[[maybe_unused]] GlCommandResultsContext& o_glCommandResultsCtx,
			[[maybe_unused]] int32_t& o_step,
			GraphicId& o_result)
		{
			glCreateBuffers(1, &o_result);
			glNamedBufferStorage(o_result, a_command.size, a_command.data.get(), a_command.flags);
			return GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			CreateTexture2dCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			[[maybe_unused]] GlCommandResultsContext& o_glCommandResultsCtx,
			int32_t& o_step,
			GraphicId& o_result)
		{
			auto const uploadCount = mistd::isize(a_command.uploads);
			if (o_step == 0)
			{
				glCreateTextures(GL_TEXTURE_2D, 1, &o_result);
				glTextureStorage2D(
					o_result, a_command.levelCount, a_command.internalFormat, a_command.size.x, a_command.size.y);

				glTextureParameteri(o_result, GL_TEXTURE_MIN_FILTER, a_command.minFilter);
				glTextureParameteri(o_result, GL_TEXTURE_MAG_FILTER, a_command.magFilter);
				if (a_command.maxAnisotropy.has_value())
				{
					glTextureParameterf(o_result, GL_TEXTURE_MAX_ANISOTROPY, *a_command.maxAnisotropy);
				}
				glTextureParameteri(o_result, GL_TEXTURE_SWIZZLE_R, a_command.swizzle[0]);
				glTextureParameteri(o_result, GL_TEXTURE_SWIZZLE_G, a_command.swizzle[1]);
				glTextureParameteri(o_result, GL_TEXTURE_SWIZZLE_B, a_command.swizzle[2]);
				glTextureParameteri(o_result, GL_TEXTURE_SWIZZLE_A, a_command.swizzle[3]);
			}
			else if (o_step <= uploadCount)
			{
				auto const& upload = a_command.uploads[o_step - 1];
				auto const* const data = static_cast<std::byte const*>(a_command.data.get()) + upload.dataOffset;
				if (upload.uploadFormat == 0)
				{
					glCompressedTextureSubImage2D(
						o_result,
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
						o_result,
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
				glGenerateTextureMipmap(o_result);
			}

			++o_step;
			auto const stepCount = 1 + uploadCount + (a_command.generateMipmaps ? 1 : 0);
			return o_step < stepCount ? GlCommandStatus::InProgress : GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			CreateVertexArrayCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			GlCommandResultsContext& o_glCommandResultsCtx,
			[[maybe_unused]] int32_t& o_step,
			GraphicId& o_result)
		{
			glCreateVertexArrays(1, &o_result);
			for (auto const& binding : a_command.bindings)
			{
				if (binding.buffer.has_value())
				{
					glVertexArrayVertexBuffer(
						o_result,
						binding.bindingIndex,
						resolve(*binding.buffer, o_glCommandResultsCtx),
						binding.offset,
						binding.stride);
				}
				if (binding.divisor != 0)
				{
					glVertexArrayBindingDivisor(o_result, binding.bindingIndex, binding.divisor);
				}
			}

			for (auto const& attribute : a_command.attributes)
			{
				glEnableVertexArrayAttrib(o_result, attribute.location);
				if (attribute.isInteger)
				{
					glVertexArrayAttribIFormat(
						o_result, attribute.location, attribute.componentCount, attribute.type, attribute.offset);
				}
				else
				{
					glVertexArrayAttribFormat(
						o_result,
						attribute.location,
						attribute.componentCount,
						attribute.type,
						attribute.isNormalized ? GL_TRUE : GL_FALSE,
						attribute.offset);
				}
				glVertexArrayAttribBinding(o_result, attribute.location, attribute.bindingIndex);
			}

			if (a_command.elementBuffer.has_value())
			{
				glVertexArrayElementBuffer(o_result, resolve(*a_command.elementBuffer, o_glCommandResultsCtx));
			}

			return GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			CreateProgramCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			[[maybe_unused]] GlCommandResultsContext& o_glCommandResultsCtx,
			[[maybe_unused]] int32_t& o_step,
			GraphicId& o_result)
		{
			auto shaders = std::vector<GraphicId>{};
			shaders.reserve(a_command.createInfo.stages.size());
			for (auto const& stage : a_command.createInfo.stages)
			{
				auto const shader = glCreateShader(stage.type);
				auto const* const source = stage.source.data();
				auto const sourceSize = static_cast<GraphicInt>(stage.source.size());
				glShaderSource(shader, 1, &source, &sourceSize);
				glCompileShader(shader);
				shaders.push_back(shader);
			}

			o_result = glCreateProgram();
			for (auto const shader : shaders)
			{
				glAttachShader(o_result, shader);
			}
			glLinkProgram(o_result);
			for (auto const shader : shaders)
			{
				glDetachShader(o_result, shader);
				glDeleteShader(shader);
			}

			return GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			AwaitProgramCommand const& a_command,
			GpuInfo const& a_gpuInfo,
			GlCommandResultsContext& o_glCommandResultsCtx,
			[[maybe_unused]] int32_t& o_step,
			GraphicId& o_result)
		{
			auto const program = resolve(a_command.program, o_glCommandResultsCtx);
			if (a_gpuInfo.hasParallelShaderCompile)
			{
				auto isCompleted = GraphicInt{ GL_FALSE };
				glGetProgramiv(program, GL_COMPLETION_STATUS_KHR, &isCompleted);
				if (isCompleted != GL_TRUE)
				{
					return GlCommandStatus::Waiting;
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
				o_result = k_invalidId;
				return GlCommandStatus::Done;
			}

			o_result = program;
			return GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			ReleaseResultsCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			GlCommandResultsContext& o_glCommandResultsCtx,
			[[maybe_unused]] int32_t& o_step,
			GraphicId& o_result)
		{
			for (auto const id : a_command.ids)
			{
				auto const index = static_cast<int64_t>(id) - static_cast<int64_t>(o_glCommandResultsCtx.firstId);
				o_glCommandResultsCtx.results[static_cast<std::size_t>(index)].reset();
			}

			o_result = k_invalidId;
			return GlCommandStatus::Done;
		}
	}

	GlCommandStatus executeGlCommand(
		GlCommand const& a_command,
		GpuInfo const& a_gpuInfo,
		GlCommandResultsContext& o_glCommandResultsCtx,
		int32_t& o_step,
		GraphicId& o_result)
	{
		return std::visit(
			[&](auto const& a_typedCommand)
			{ return execute(a_typedCommand, a_gpuInfo, o_glCommandResultsCtx, o_step, o_result); },
			a_command);
	}
}
