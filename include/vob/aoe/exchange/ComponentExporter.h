#pragma once

#include <vob/aoe/debug/Check.h>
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
	class ComponentExporter;

	template <
		typename TComponent,
		typename TCopier,
		typename TEntityTranslator,
		typename... TGets,
		typename TExclude>
	class ComponentExporter<TComponent, TCopier, TEntityTranslator, entt::get_t<TGets...>, TExclude>
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
			m_entities.init(a_wdar);
			m_copier.init(a_wdar);
			m_entityTranslator.init(a_wdar);
		}

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry& a_excRegistry,
			[[maybe_unused]] EventPool& a_excEvents) const
		{
			auto const entities = m_entities.get(a_wdap, TExclude{});
			for (auto const entity : entities)
			{
				auto const excEntity = m_entityTranslator(a_wdap, entity);
				VOB_AOE_CHECK_TERMINATE_SLOW(excEntity != entt::null, "Exported entity isn't mapped.");

				if (!a_excRegistry.valid(excEntity))
				{
					auto const createdEntity = a_excRegistry.create(excEntity);
					VOB_AOE_CHECK_TERMINATE(createdEntity == excEntity, "Exchange entity mismatch.");
				}

				m_copier(
					a_wdap,
					entities.template get<TComponent const>(entity),
					a_excRegistry.get_or_emplace<TComponent>(excEntity));
			}
		}

	private:
		aoeng::EcsWorldViewRef<TComponent const, TGets const...> m_entities;
		TCopier m_copier;
		TEntityTranslator m_entityTranslator;
	};
}
