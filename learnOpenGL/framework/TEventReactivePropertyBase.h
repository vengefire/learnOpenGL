#pragma once

#include "../../learnOpenGL/framework/property/TPropertyBase.h"
#include "../../learnOpenGL/framework/property/TPropertyBehaviorBase.h"
#include "../../learnOpenGL/framework/events/TEventBase.h"
#include "../../learnOpenGL/framework/behavior/event/base/EventBehaviorBase.h"
#include "../../learnOpenGL/framework/behavior/event/base/TEventBehaviorBase.h"

namespace framework
{
  template <class TEntityProperty>
  class TEventReactivePropertyBase :
    public framework::TPropertyBase<TEntityProperty>
  {
  public:
    using Property = framework::TPropertyBase<TEntityProperty>;
    using PropertyBehavior = framework::TPropertyBehaviorBase<Property>;
    using BehaviorData = framework::tPropertyBehaviorData<Property>;
    using EventBehaviorBase = framework::EventBehaviorBase;

	TEventReactivePropertyBase() : Property()
    {
    }

    TEventReactivePropertyBase(const TEntityProperty& property_value)
      : Property(property_value),
        _pDefaultPropertyBehavior(std::make_shared<PropertyBehavior>(property_value, this))
    {
    }

    TEventReactivePropertyBase(const TEntityProperty& property_value, const std::optional<TEntityProperty>& min_value,
                        const std::optional<TEntityProperty>& max_value)
      : framework::TPropertyBase<TEntityProperty>(property_value, min_value, max_value),
        _pDefaultPropertyBehavior(std::make_shared<PropertyBehavior>(property_value, this))
    {
    }

    TEventReactivePropertyBase(const TEntityProperty& property_value, const std::optional<TEntityProperty>& default_value)
      : framework::TPropertyBase<TEntityProperty>(property_value, default_value),
        _pDefaultPropertyBehavior(std::make_shared<PropertyBehavior>(property_value, this))
    {
    }

    TEventReactivePropertyBase(const TEventReactivePropertyBase& other)
      : framework::TPropertyBase<TEntityProperty>(other)
    {
    }

    TEventReactivePropertyBase(TEventReactivePropertyBase&& other) noexcept
        : framework::TPropertyBase<TEntityProperty>(std::move(other)),
        _pDefaultPropertyBehavior(std::make_shared<PropertyBehavior>(this->property_value_, this))
    {
    }

    TEventReactivePropertyBase& operator=(const TEventReactivePropertyBase& other)
    {
      if (this == &other)
        return *this;
      framework::TPropertyBase<TEntityProperty>::operator =(other);
      return *this;
    }

    TEventReactivePropertyBase& operator=(TEventReactivePropertyBase&& other) noexcept
    {
      if (this == &other)
        return *this;
      framework::TPropertyBase<TEntityProperty>::operator =(std::move(other));
      return *this;
    }

    template <class TEvent>
    void AddEventBehavior(
      std::shared_ptr<TEvent> pEvent,
      const std::function<BehaviorData(
        const typename TEvent::event_data_type&)>& event_data_transform_handler)
    {
      if (!pEvent)
      {
        throw std::invalid_argument("Cannot register behavior for a null event");
      }

      auto eventBehavior =
        std::make_shared<framework::TEventBehaviorBase<
          typename TEvent::event_data_type, BehaviorData>>(
          _pDefaultPropertyBehavior, event_data_transform_handler);
      _event_behaviors_.emplace_back(eventBehavior);
      pEvent->register_subscriber(std::static_pointer_cast<
        framework::TEventSubscriberBase<typename TEvent::event_data_type>>(eventBehavior));
    }

    template <class TEvent>
    void AddEventBehavior(std::shared_ptr<TEvent> pEvent, const BehaviorData& behaviorData)
    {
      AddEventBehavior(std::move(pEvent), [behaviorData](const typename TEvent::event_data_type&)
      {
        return behaviorData;
      });
    }

  protected:
    std::shared_ptr<PropertyBehavior> _pDefaultPropertyBehavior;
    std::vector<std::shared_ptr<EventBehaviorBase>> _event_behaviors_;
  };

  using EventPropertyBool = TEventReactivePropertyBase<bool>;
  using EventPropertyInt = TEventReactivePropertyBase<int>;
  using EventPropertyFloat = TEventReactivePropertyBase<float>;
  using EventProperty2Vec = TEventReactivePropertyBase<glm::vec2>;
  using EventProperty3Vec = TEventReactivePropertyBase<glm::vec3>;
  using EventProperty4Vec = TEventReactivePropertyBase<glm::vec4>;
}
