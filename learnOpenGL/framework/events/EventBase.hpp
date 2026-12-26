#pragma once
#include <memory>
#include <string>
#include <vector>

#include "EventDataBase.h"
#include "EventSubscriberBase.h"

namespace framework
{
	class EventBase
	{
	public:
		EventBase(std::string event_name) : event_name_(std::move(event_name)), pEvent_data_(nullptr)
		{
		}

		EventBase(std::string event_name, std::shared_ptr<EventDataBase> pEvent_data) :
			event_name_(std::move(event_name)),
			pEvent_data_(std::move(pEvent_data))
		{
		}

		virtual ~EventBase() = default;
		virtual const std::string& get_event_name() const { return event_name_; }
		virtual std::shared_ptr<EventDataBase> get_event_data() const { return pEvent_data_; }
		// virtual std::shared_ptr<EventDataBase> get_event_data() const = 0;

		virtual void emit_event()
		{
			// Remove expired subscribers before notifying
			std::erase_if(subscribers_, [](const auto& subscriber)
			{
				return subscriber.expired();
			});

			for (const auto& subscriber : subscribers_)
			{
				auto locked_subscriber = subscriber.lock();
				if (locked_subscriber)
				{
					locked_subscriber->handle_event(get_event_data());
				}
			}
		}

		virtual void emit_event(std::shared_ptr<EventDataBase> pEvent_data) = 0;

	protected:
		virtual void register_subscriber(std::shared_ptr<EventSubscriberBase> subscriber)
		{
			subscribers_.emplace_back(std::move(subscriber));
		}

		std::string event_name_;
		std::shared_ptr<EventDataBase> pEvent_data_;
		std::vector<std::weak_ptr<EventSubscriberBase>> subscribers_;
	};
}
