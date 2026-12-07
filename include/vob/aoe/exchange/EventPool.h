#pragma once

#include <memory>
#include <ranges>
#include <span>
#include <type_traits>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>


namespace vob::aoexc
{
	class EventPool
	{
	public:
		template <typename TEvent>
		void addEvent(TEvent&& a_event)
		{
			getOrCreateEvents<std::remove_cvref_t<TEvent>>().push_back(std::forward<TEvent>(a_event));
		}

		template <typename TEvent>
		void addEvents(std::vector<TEvent> const& a_events)
		{
			auto& events = getOrCreateEvents<TEvent>();
			events.insert_range(events.end(), a_events);
		}

		template <typename TEvent>
		std::span<TEvent const> getEvents() const
		{
			auto const eventListIt = m_eventLists.find(typeid(TEvent));
			if (eventListIt == m_eventLists.end())
			{
				return {};
			}

			return static_cast<EventList<TEvent> const&>(*eventListIt->second).m_events;
		}

		template <typename TEvent>
		std::span<TEvent> consumeEvents()
		{
			auto const eventListIt = m_eventLists.find(typeid(TEvent));
			if (eventListIt == m_eventLists.end())
			{
				return {};
			}

			return static_cast<EventList<TEvent>&>(*eventListIt->second).m_events;
		}

		void clear()
		{
			for (auto& eventListEntry : m_eventLists)
			{
				eventListEntry.second->clear();
			}
		}

		void merge(EventPool& a_eventPool)
		{
			for (auto& newEventListEntry : a_eventPool.m_eventLists)
			{
				auto eventListIt = m_eventLists.find(newEventListEntry.first);
				if (eventListIt != m_eventLists.end())
				{
					eventListIt->second->merge(*newEventListEntry.second);
				}
				else
				{
					m_eventLists.emplace(newEventListEntry.first, newEventListEntry.second->stealClone());
				}
			}
		}

	private:
		struct AEventList
		{
			virtual ~AEventList() = default;

			virtual void clear() = 0;
			virtual void merge(AEventList& a_eventList) = 0;
			virtual std::shared_ptr<AEventList> stealClone() = 0;
		};

		template <typename TEvent>
		struct EventList : AEventList
		{
			explicit EventList(std::vector<TEvent> a_events = {})
				: m_events{ std::move(a_events) }
			{
			}

			void clear() override
			{
				m_events.clear();
			}

			void merge(AEventList& a_eventList) override
			{
				auto& newEvents = static_cast<EventList<TEvent>&>(a_eventList).m_events;
				m_events.insert_range(m_events.end(), newEvents | std::views::as_rvalue);
				newEvents.clear();
			}

			std::shared_ptr<AEventList> stealClone() override
			{
				std::vector<TEvent> events;
				std::swap(events, m_events);
				return std::make_shared<EventList<TEvent>>(std::move(events));
			}

			std::vector<TEvent> m_events;
		};

		template <typename TEvent>
		std::vector<TEvent>& getOrCreateEvents()
		{
			auto& eventList = m_eventLists[typeid(TEvent)];
			if (eventList == nullptr)
			{
				eventList = std::make_shared<EventList<TEvent>>();
			}

			return static_cast<EventList<TEvent>&>(*eventList).m_events;
		}

		std::unordered_map<std::type_index, std::shared_ptr<AEventList>> m_eventLists;
	};

}
