#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/AssignmentCopier.h>
#include <vob/aoe/exchange/EntityTranslators.h>
#include <vob/aoe/exchange/EventPool.h>

#include <entt/entt.hpp>


namespace vob::aoexc
{
	template <
		typename TComponent,
		typename TCopier = AssignmentCopier,
		typename TEntityTranslator = SameEntity,
		typename TGet = entt::get_t<>,
		typename TExclude = entt::exclude_t<>>
	class ComponentImporter;

	template <
		typename TComponent,
		typename TCopier,
		typename TEntityTranslator,
		typename... TGets,
		typename TExclude>
	class ComponentImporter<TComponent, TCopier, TEntityTranslator, entt::get_t<TGets...>, TExclude>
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
			auto const excEntities = a_excRegistry.view<TComponent const, TGets const...>(TExclude{});
			for (auto const excEntity : excEntities)
			{
				auto const entity = m_entityTranslator(a_wdap, excEntity);
				if (entity == entt::null)
				{
					continue;
				}

				auto& component = components.contains(entity) ? components.get(entity) : components.emplace(entity);
				m_copier(a_wdap, excEntities.template get<TComponent const>(excEntity), component);
			}
		}

	private:
		aoeng::EcsWorldComponentStorageRef<TComponent> m_components;
		TCopier m_copier;
		TEntityTranslator m_entityTranslator;
	};
}
