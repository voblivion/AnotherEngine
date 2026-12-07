#pragma once

#include "vob/aoe/rendering/contexts/GlCommandPostingContext.h"

#include "vob/aoe/engine/EcsWorldDataAccess.h"
#include "vob/aoe/exchange/EventPool.h"

#include <entt/entt.hpp>


namespace vob::aoegl
{
	class GlCommandImporter
	{
	  public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry const& a_excRegistry,
			aoexc::EventPool const& a_excEvents) const;

	  private:
		aoeng::EcsWorldContextRef<GlCommandPostingContext> m_glCommandPostingCtx;
	};
}
