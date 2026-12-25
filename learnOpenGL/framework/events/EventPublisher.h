#pragma once
#include <format>
#include <iostream>
#include <stdexcept>
#include <typeindex>
#include <unordered_map>

#include "TEventBase.h"

namespace framework::events
{
  class EventPublisher
  {
  public:
    EventPublisher() = default;
    virtual ~EventPublisher() = default;

    template <typename TEvent>
    std::shared_ptr<TEvent> add_event(std::shared_ptr<TEvent> event)
    {
      if (!event)
      {
        throw std::invalid_argument("Cannot add a null event");
      }

      auto existingEvent = events_.try_emplace(std::type_index(typeid(*event)), event).first;
      return std::dynamic_pointer_cast<TEvent>(existingEvent->second);
    }

    template <typename TEvent>
    std::shared_ptr<TEvent> get_event() const
    {
      auto event = events_.find(std::type_index(typeid(TEvent)));
      if (event != events_.end())
      {
        return std::dynamic_pointer_cast<TEvent>(event->second);
      }
      return nullptr;
    }

    template <typename TEvent>
    void emit_event() const
    {
      if (auto event = get_event<TEvent>())
      {
        event->emit_event();
      }
      else
      {
        std::cout << std::format("Event type {} not found\n", typeid(TEvent).name());
      }
    }

    template <typename TEvent>
    void emit_event(std::shared_ptr<typename TEvent::event_data_type> pEventData) const
    {
      if (auto event = get_event<TEvent>())
      {
        event->emit_event(std::move(pEventData));
      }
      else
      {
        std::cout << std::format("Event type {} not found\n", typeid(TEvent).name());
      }
    }

    template <typename TEvent>
    void register_subscriber(
      std::shared_ptr<TEventSubscriberBase<typename TEvent::event_data_type>> subscriber)
    {
      if (auto event = get_event<TEvent>())
      {
        event->register_subscriber(std::move(subscriber));
      }
      else
      {
        throw std::runtime_error("Event type not found");
      }
    }

    void publish_events()
    {
      for (const auto& event : events_)
      {
        if (event.second)
        {
          event.second->emit_event();
        }
      }
      events_.clear();
    }
  protected:
    std::unordered_map<std::type_index, std::shared_ptr<EventBase>> events_;
  private:
  };

}
