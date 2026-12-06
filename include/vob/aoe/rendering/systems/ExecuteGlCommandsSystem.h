#pragma once

#include "vob/aoe/rendering/contexts/GlCommandExecutionBudgetContext.h"
#include "vob/aoe/rendering/contexts/GlCommandExecutionStateContext.h"
#include "vob/aoe/rendering/contexts/GlCommandQueueContext.h"
#include "vob/aoe/rendering/contexts/GpuInfoContext.h"

#include "vob/aoe/engine/EcsWorldDataAccess.h"


namespace vob::aoegl
{
	class ExecuteGlCommandsSystem
	{
	  public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);
		void execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const;

	  private:
		aoeng::EcsWorldContextRef<GpuInfoContext const> m_gpuInfoCtx;
		aoeng::EcsWorldContextRef<GlCommandExecutionBudgetContext const> m_glCommandExecutionBudgetCtx;
		aoeng::EcsWorldContextRef<GlCommandQueueContext> m_glCommandQueueCtx;
		aoeng::EcsWorldContextRef<GlCommandExecutionStateContext> m_glCommandExecutionStateCtx;
	};
}
