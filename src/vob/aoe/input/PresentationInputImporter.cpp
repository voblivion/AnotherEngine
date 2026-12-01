#include <vob/aoe/input/PresentationInputImporter.h>

#include <vob/aoe/input/PresentationInputContext.h>


namespace vob::aoein
{
	void PresentationInputImporter::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_presentationInputBindingCtx.init(a_wdar);
		m_gameInputCtx.init(a_wdar);
	}

	void PresentationInputImporter::clearTransients(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		m_gameInputCtx.get(a_wdap).flushEvents();
	}

	void PresentationInputImporter::execute(
		aoeng::EcsWorldDataAccessProvider const& a_wdap,
		entt::registry const& a_excRegistry,
		aoexc::EventPool const& a_excEvents) const
	{
		auto const& presentationInputBindingCtx = m_presentationInputBindingCtx.get(a_wdap);
		auto& gameInputCtx = m_gameInputCtx.get(a_wdap);

		auto const& presInputValues = a_excRegistry.ctx().get<PresentationInputContext>().values;
		for (auto const [presInputValueId, simInputValueId] : presentationInputBindingCtx.inputValueIds)
		{
			gameInputCtx.setValue(simInputValueId, presInputValues[presInputValueId.id]);
		}

		for (auto const presInputEventId : a_excEvents.getEvents<GameInputEventId>())
		{
			auto const inputEventIdIt = presentationInputBindingCtx.inputEventIds.find(presInputEventId);
			if (inputEventIdIt != presentationInputBindingCtx.inputEventIds.end())
			{
				gameInputCtx.addEvent(inputEventIdIt->second);
			}
		}
	}
}
