#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/EntityTranslators.h>
#include <vob/aoe/exchange/EventPool.h>
#include <vob/aoe/spacetime/InterpolatedTransform.h>
#include <vob/aoe/spacetime/InterpolationTimeComponent.h>

#include <entt/entt.hpp>


namespace vob::aoest
{
	class InterpolationImporter
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry const& a_excRegistry,
			aoexc::EventPool const& a_excEvents) const;

	private:
		aoeng::EcsWorldViewRef<InterpolatedPosition, InterpolatedRotation, InterpolationTimeComponent>
			m_interpolatedEntities;
		aoexc::ToOurEntity m_toOurEntity;
	};
}
