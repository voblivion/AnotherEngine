#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/AssignmentCopier.h>
#include <vob/aoe/exchange/EventPool.h>

#include <entt/entt.hpp>


namespace vob::aoexc
{
	template <typename TContext, typename TCopier = AssignmentCopier>
	class ContextImporter
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
			m_ctx.init(a_wdar);
			m_copier.init(a_wdar);
		}

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry const& a_excRegistry,
			[[maybe_unused]] EventPool const& a_excEvents) const
		{
			m_copier(a_wdap, a_excRegistry.ctx().get<TContext>(), m_ctx.get(a_wdap));
		}

	private:
		aoeng::EcsWorldContextRef<TContext> m_ctx;
		TCopier m_copier;
	};
}
