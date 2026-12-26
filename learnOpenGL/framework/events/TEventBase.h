#pragma once
#include <stdexcept>

#include "EventBase.hpp"
#include "TEventSubscriberBase.h"

namespace framework
{
  template <typename TEventData>
  class TEventBase : public framework::EventBase
  {
  public:
    using event_data_type = TEventData;
    TEventBase(std::string event_name)
      : framework::EventBase(std::move(event_name)) {}

    ~TEventBase() override = default;

    void emit_event(std::shared_ptr<EventDataBase> pEventData) override
    {
      auto typedEventData = std::dynamic_pointer_cast<TEventData>(pEventData);
      if (pEventData && !typedEventData)
      {
        throw std::invalid_argument("Event payload type does not match event type");
      }
      emit_event(std::move(typedEventData));
    }

    void emit_event(std::shared_ptr<TEventData> pEvent_data)
    {
      EventBase::emit_event(pEvent_data);
    }

    void register_subscriber(std::shared_ptr<TEventSubscriberBase<TEventData>> subscriber)
    {
      EventBase::register_subscriber(std::move(subscriber));
    }

  protected:
  };
}
