#pragma once

#include <vob/aoe/engine/EcsEntitySyncContext.h>
#include <vob/aoe/engine/EcsWorldDataAccess.h>

#include <entt/entt.hpp>


namespace vob::aoexc
{
	class SameEntity
	{
	public:
		void init([[maybe_unused]] aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
		}

		entt::entity operator()(
			[[maybe_unused]] aoeng::EcsWorldDataAccessProvider const& a_wdap, entt::entity const a_entity) const
		{
			return a_entity;
		}
	};

	class ToOurEntity
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
			m_entitySyncCtx.init(a_wdar);
		}

		entt::entity operator()(aoeng::EcsWorldDataAccessProvider const& a_wdap, entt::entity const a_entity) const
		{
			return m_entitySyncCtx.get(a_wdap).tryGetOurEntity(a_entity);
		}

	private:
		aoeng::EcsWorldContextRef<aoeng::EcsEntitySyncContext const> m_entitySyncCtx;
	};

	class ToTheirEntity
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
			m_entitySyncCtx.init(a_wdar);
		}

		entt::entity operator()(aoeng::EcsWorldDataAccessProvider const& a_wdap, entt::entity const a_entity) const
		{
			return m_entitySyncCtx.get(a_wdap).tryGetTheirEntity(a_entity);
		}

	private:
		aoeng::EcsWorldContextRef<aoeng::EcsEntitySyncContext const> m_entitySyncCtx;
	};
}
