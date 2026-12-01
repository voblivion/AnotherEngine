#include <vob/aoe/input/PresentationInputExporter.h>

#include <vob/aoe/input/PresentationInputContext.h>


namespace vob::aoein
{
	void PresentationInputExporter::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_gameInputCtx.init(a_wdar);
	}

	void PresentationInputExporter::execute(
		aoeng::EcsWorldDataAccessProvider const& a_wdap,
		entt::registry& a_excRegistry,
		aoexc::EventPool& a_excEvents) const
	{
		auto const& gameInputCtx = m_gameInputCtx.get(a_wdap);
		a_excRegistry.ctx().emplace<PresentationInputContext>().values = gameInputCtx.getValues();
		a_excEvents.addEvents(gameInputCtx.getEvents());
	}
}
