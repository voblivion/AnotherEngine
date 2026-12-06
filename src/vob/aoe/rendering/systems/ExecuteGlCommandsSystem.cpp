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
		m_glCommandQueueCtx.init(a_wdar);
		m_glCommandExecutionStateCtx.init(a_wdar);
	}

	void ExecuteGlCommandsSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		auto const deadline =
			std::chrono::high_resolution_clock::now() + m_glCommandExecutionBudgetCtx.get(a_wdap).budget;
		auto const& gpuInfo = m_gpuInfoCtx.get(a_wdap).gpuInfo.get();
		auto& glCommandQueueCtx = m_glCommandQueueCtx.get(a_wdap);
		auto& glCommandExecutionStateCtx = m_glCommandExecutionStateCtx.get(a_wdap);

		glCommandQueueCtx.newResults.clear();

		auto hasExecutedStep = false;
		while (!glCommandQueueCtx.commands.empty()
			&& (!hasExecutedStep || std::chrono::high_resolution_clock::now() < deadline))
		{
			auto const status = executeGlCommand(
				glCommandQueueCtx.commands.front(),
				gpuInfo,
				glCommandQueueCtx.results,
				glCommandExecutionStateCtx.frontStep,
				glCommandExecutionStateCtx.frontResult);
			hasExecutedStep = true;

			if (status == GlCommandStatus::Waiting)
			{
				break;
			}

			if (status == GlCommandStatus::Done)
			{
				glCommandQueueCtx.results.push_back(glCommandExecutionStateCtx.frontResult);
				glCommandQueueCtx.newResults.push_back(glCommandExecutionStateCtx.frontResult);
				glCommandQueueCtx.commands.pop_front();
				glCommandExecutionStateCtx.frontStep = 0;
				glCommandExecutionStateCtx.frontResult = k_invalidId;
			}
		}

		aoest::sleepUntil(deadline);
	}
}
