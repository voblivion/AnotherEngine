#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/AssignmentCopier.h>
#include <vob/aoe/exchange/EventPool.h>

#include <entt/entt.hpp>


namespace vob::aoexc
{
	template <typename TContext, typename TCopier = AssignmentCopier>
	class ContextExporter
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
			m_ctx.init(a_wdar);
			m_copier.init(a_wdar);
		}

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry& a_excRegistry,
			[[maybe_unused]] EventPool& a_excEvents) const
		{
			m_copier(a_wdap, m_ctx.get(a_wdap), a_excRegistry.ctx().emplace<TContext>());
		}

	private:
		aoeng::EcsWorldContextRef<TContext const> m_ctx;
		TCopier m_copier;
	};
}
