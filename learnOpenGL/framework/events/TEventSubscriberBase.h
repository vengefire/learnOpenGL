#pragma once
#include "EventSubscriberBase.h"

namespace framework::events
{
	template <class TEventData>
	class TEventSubscriberBase : public EventSubscriberBase
	{
	public:
		TEventSubscriberBase() = default;
		~TEventSubscriberBase() override = default;

		TEventSubscriberBase(const TEventSubscriberBase& other)
			: EventSubscriberBase(other)
		{
		}

		TEventSubscriberBase(TEventSubscriberBase&& other) noexcept
			: EventSubscriberBase(std::move(other))
		{
		}

		TEventSubscriberBase& operator=(const TEventSubscriberBase& other)
		{
			if (this == &other)
				return *this;
			EventSubscriberBase::operator =(other);
			return *this;
		}

		TEventSubscriberBase& operator=(TEventSubscriberBase&& other) noexcept
		{
			if (this == &other)
				return *this;
			EventSubscriberBase::operator =(std::move(other));
			return *this;
		}

		// This method should be overridden by derived classes to handle the event
		virtual void handle_event(std::shared_ptr<TEventData> pEventData) = 0;

		void handle_event(std::shared_ptr<EventDataBase> pEventData) override
		{
			this->handle_event(std::static_pointer_cast<TEventData>(pEventData));
		}
	};
}
