#pragma once

#include "vob/aoe/rendering/contexts/GlCommandAsyncResultsContext.h"
#include "vob/aoe/rendering/contexts/GlCommandPostingContext.h"
#include "vob/aoe/rendering/contexts/GlCommandResultsContext.h"

#include "vob/aoe/engine/EcsWorldDataAccess.h"


namespace vob::aoegl
{
	class ApplyGlCommandResultsSystem
	{
	  public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);
		void execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const;

	  private:
		aoeng::EcsWorldContextRef<GlCommandResultsContext const> m_glCommandResultsCtx;
		aoeng::EcsWorldContextRef<GlCommandAsyncResultsContext> m_glCommandAsyncResultsCtx;
		aoeng::EcsWorldContextRef<GlCommandPostingContext> m_glCommandPostingCtx;
	};
}
