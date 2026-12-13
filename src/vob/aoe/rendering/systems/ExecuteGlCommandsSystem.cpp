#include "vob/aoe/rendering/systems/ExecuteGlCommandsSystem.h"

#include "vob/aoe/rendering/commands/GlCommandUtils.h"
#include "vob/aoe/spacetime/TimeUtils.h"

#include <chrono>
#include <optional>
#include <utility>
#include <variant>


namespace vob::aoegl
{
	void ExecuteGlCommandsSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_gpuInfoCtx.init(a_wdar);
		m_glCommandExecutionBudgetCtx.init(a_wdar);
		m_glCommandPostingCtx.init(a_wdar);
		m_glCommandExecutionStateCtx.init(a_wdar);
		m_glCommandResultsCtx.init(a_wdar);
	}

	void ExecuteGlCommandsSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		auto const deadline =
			std::chrono::high_resolution_clock::now() + m_glCommandExecutionBudgetCtx.get(a_wdap).budget;
		auto const& gpuInfo = m_gpuInfoCtx.get(a_wdap).gpuInfo.get();
		auto& glCommandPostingCtx = m_glCommandPostingCtx.get(a_wdap);
		auto& glCommandExecutionStateCtx = m_glCommandExecutionStateCtx.get(a_wdap);
		auto& glCommandResultsCtx = m_glCommandResultsCtx.get(a_wdap);

		glCommandResultsCtx.results.clear();
		for (auto& command : glCommandPostingCtx.commands)
		{
			glCommandExecutionStateCtx.commands.push_back(std::move(command));
		}
		glCommandPostingCtx.commands.clear();

		auto hasExecutedStep = false;
		while (!glCommandExecutionStateCtx.commands.empty()
			&& (!hasExecutedStep || std::chrono::high_resolution_clock::now() < deadline))
		{
			auto const status = executeGlCommand(gpuInfo, glCommandExecutionStateCtx);
			hasExecutedStep = true;

			if (status == GlCommandStatus::Waiting)
			{
				break;
			}

			if (status == GlCommandStatus::Done)
			{
				auto const result =
					std::holds_alternative<ReleaseResultsCommand>(glCommandExecutionStateCtx.commands.front())
					? std::optional<GraphicId>{}
					: std::optional<GraphicId>{ glCommandExecutionStateCtx.frontResult };
				glCommandExecutionStateCtx.results.emplace_back(result);
				glCommandResultsCtx.results.push_back(GlCommandResult{ result });

				while (!glCommandExecutionStateCtx.results.empty()
					&& !glCommandExecutionStateCtx.results.front().has_value())
				{
					glCommandExecutionStateCtx.results.pop_front();
					glCommandExecutionStateCtx.firstResultId =
						GlCommandId{ static_cast<int64_t>(glCommandExecutionStateCtx.firstResultId) + 1 };
				}

				glCommandExecutionStateCtx.commands.pop_front();
				glCommandExecutionStateCtx.frontStep = 0;
				glCommandExecutionStateCtx.frontResult = k_invalidId;
			}
		}

		aoest::sleepUntil(deadline);
	}
}
