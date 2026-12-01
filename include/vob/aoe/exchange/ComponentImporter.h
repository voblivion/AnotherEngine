#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/AssignmentCopier.h>
#include <vob/aoe/exchange/EntityTranslators.h>
#include <vob/aoe/exchange/EventPool.h>

#include <entt/entt.hpp>


namespace vob::aoexc
{
	template <typename TComponent, typename TCopier = AssignmentCopier, typename TEntityTranslator = SameEntity>
	class ComponentImporter
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
			m_components.init(a_wdar);
			m_copier.init(a_wdar);
			m_entityTranslator.init(a_wdar);
		}

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry const& a_excRegistry,
			[[maybe_unused]] EventPool const& a_excEvents) const
		{
			auto& components = m_components.get(a_wdap);
			for (auto [excEntity, excComponent] : a_excRegistry.view<TComponent>().each())
			{
				auto const entity = m_entityTranslator(a_wdap, excEntity);
				if (components.contains(entity))
				{
					m_copier(a_wdap, excComponent, components.get(entity));
				}
			}
		}

	private:
		aoeng::EcsWorldComponentStorageRef<TComponent> m_components;
		TCopier m_copier;
		TEntityTranslator m_entityTranslator;
	};
}
