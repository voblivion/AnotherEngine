#include "vob/aoe/rendering/commands/GlCommandResultExporter.h"


namespace vob::aoegl
{
	void GlCommandResultExporter::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_glCommandResultsCtx.init(a_wdar);
	}

	void GlCommandResultExporter::execute(
		aoeng::EcsWorldDataAccessProvider const& a_wdap,
		[[maybe_unused]] entt::registry& a_excRegistry,
		aoexc::EventPool& a_excEvents) const
	{
		for (auto const& result : m_glCommandResultsCtx.get(a_wdap).results)
		{
			a_excEvents.addEvent(result);
		}
	}
}
