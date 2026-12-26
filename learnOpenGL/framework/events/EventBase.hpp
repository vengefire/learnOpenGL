#pragma once
#include <memory>
#include <string>
#include <vector>
#include <utility>
#include <cassert>

#include "EventDataBase.h"
#include "EventSubscriberBase.h"

namespace framework
{
	class EventBase
	{
	public:
		EventBase(std::string event_name) : event_name_(std::move(event_name))
		{
		}

		virtual ~EventBase() = default;
		virtual const std::string& get_event_name() const { return event_name_; }
		// virtual std::shared_ptr<EventDataBase> get_event_data() const = 0;

		virtual void emit_event(std::shared_ptr<EventDataBase> event_data)
		{
			assert(event_data && "Event data cannot be null");
			// Remove expired subscribers before notifying
			std::erase_if(subscribers_, [](const auto& subscriber) {return subscriber.expired();});

			// Snapshot of subscribers to avoid issues if subscribers modify the list during notification
			auto snapshot = subscribers_;

			for (const auto& subscriber : snapshot)
			{
				auto locked_subscriber = subscriber.lock();
				if (locked_subscriber)
				{
					locked_subscriber->handle_event(event_data);
				}
			}

			std::erase_if(subscribers_, [](const auto& subscriber) {return subscriber.expired();});
		}

	protected:
		virtual void register_subscriber(std::shared_ptr<EventSubscriberBase> subscriber)
		{
			subscribers_.emplace_back(std::move(subscriber));
		}

		std::string event_name_;
		std::vector<std::weak_ptr<EventSubscriberBase>> subscribers_;
	};
}
