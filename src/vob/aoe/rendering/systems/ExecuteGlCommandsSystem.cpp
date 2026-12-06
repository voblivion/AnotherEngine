#include "vob/aoe/rendering/systems/ExecuteGlCommandsSystem.h"

#include "vob/aoe/rendering/commands/GlCommandUtils.h"
#include "vob/aoe/spacetime/TimeUtils.h"

#include <chrono>


namespace vob::aoegl
{
	void ExecuteGlCommandsSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_gpuInfoCtx.init(a_wdar);
		m_glCommandExecutionBudgetCtx.init(a_wdar);
		m_glCommandPostingCtx.init(a_wdar);
		m_glCommandResultsCtx.init(a_wdar);
		m_glCommandExecutionStateCtx.init(a_wdar);
	}

	void ExecuteGlCommandsSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		auto const deadline =
			std::chrono::high_resolution_clock::now() + m_glCommandExecutionBudgetCtx.get(a_wdap).budget;
		auto const& gpuInfo = m_gpuInfoCtx.get(a_wdap).gpuInfo.get();
		auto& glCommandPostingCtx = m_glCommandPostingCtx.get(a_wdap);
		auto& glCommandResultsCtx = m_glCommandResultsCtx.get(a_wdap);
		auto& glCommandExecutionStateCtx = m_glCommandExecutionStateCtx.get(a_wdap);

		auto hasExecutedStep = false;
		while (!glCommandPostingCtx.commands.empty()
			&& (!hasExecutedStep || std::chrono::high_resolution_clock::now() < deadline))
		{
			auto const status = executeGlCommand(
				glCommandPostingCtx.commands.front(),
				gpuInfo,
				glCommandResultsCtx.results,
				glCommandExecutionStateCtx.frontStep,
				glCommandExecutionStateCtx.frontResult);
			hasExecutedStep = true;

			if (status == GlCommandStatus::Waiting)
			{
				break;
			}

			if (status == GlCommandStatus::Done)
			{
				glCommandResultsCtx.results.push_back(glCommandExecutionStateCtx.frontResult);
				glCommandPostingCtx.commands.pop_front();
				glCommandExecutionStateCtx.frontStep = 0;
				glCommandExecutionStateCtx.frontResult = k_invalidId;
			}
		}

		aoest::sleepUntil(deadline);
	}
}
