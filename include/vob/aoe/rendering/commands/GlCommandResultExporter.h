#pragma once

#include "vob/aoe/rendering/contexts/GlCommandResultsContext.h"

#include "vob/aoe/engine/EcsWorldDataAccess.h"
#include "vob/aoe/exchange/EventPool.h"

#include <entt/entt.hpp>


namespace vob::aoegl
{
	class GlCommandResultExporter
	{
	  public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry& a_excRegistry,
			aoexc::EventPool& a_excEvents) const;

	  private:
		aoeng::EcsWorldContextRef<GlCommandResultsContext const> m_glCommandResultsCtx;
	};
}
