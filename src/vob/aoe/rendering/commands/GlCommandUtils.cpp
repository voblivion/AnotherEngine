#include <vob/aoe/rendering/commands/GlCommandUtils.h>

#include <vob/aoe/debug/Check.h>
#include <vob/aoe/rendering/BufferUtils.h>
#include <vob/aoe/rendering/TextureUtils.h>
#include <vob/aoe/rendering/VertexArrayUtils.h>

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
			o_result = createBuffer(a_command.createInfo, a_command.data.get());
			return GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			CreateTexture2dCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			[[maybe_unused]] GlCommandResultsContext& o_glCommandResultsCtx,
			int32_t& o_step,
			GraphicId& o_result)
		{
			auto const uploadCount = mistd::isize(a_command.createInfo.uploads);
			if (o_step == 0)
			{
				o_result = createTextureStorage(a_command.createInfo);
			}
			else if (o_step <= uploadCount)
			{
				uploadTextureLevel(o_result, a_command.createInfo, o_step - 1, a_command.data.get());
			}
			else
			{
				generateTextureMipmaps(o_result);
			}

			++o_step;
			auto const stepCount = 1 + uploadCount + (a_command.createInfo.generateMipmaps ? 1 : 0);
			return o_step < stepCount ? GlCommandStatus::InProgress : GlCommandStatus::Done;
		}

		GlCommandStatus execute(
			CreateVertexArrayCommand const& a_command,
			[[maybe_unused]] GpuInfo const& a_gpuInfo,
			GlCommandResultsContext& o_glCommandResultsCtx,
			[[maybe_unused]] int32_t& o_step,
			GraphicId& o_result)
		{
			auto bindingBuffers = std::vector<GraphicId>{};
			bindingBuffers.reserve(a_command.bindingBuffers.size());
			for (auto const& bindingBuffer : a_command.bindingBuffers)
			{
				bindingBuffers.push_back(
					bindingBuffer.has_value() ? resolve(*bindingBuffer, o_glCommandResultsCtx) : k_invalidId);
			}
			auto const elementBuffer = a_command.elementBuffer.has_value()
				? resolve(*a_command.elementBuffer, o_glCommandResultsCtx)
				: k_invalidId;

			o_result = createVertexArray(a_command.createInfo, bindingBuffers, elementBuffer);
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
