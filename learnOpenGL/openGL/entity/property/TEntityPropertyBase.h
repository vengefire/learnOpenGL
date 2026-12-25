#pragma once

#include "../../learnOpenGL/framework/property/TPropertyBase.h"
#include "../../learnOpenGL/framework/property/TPropertyBehaviorBase.h"
#include "../../learnOpenGL/framework/events/TEventBase.h"
#include "../../learnOpenGL/framework/behavior/event/base/EventBehaviorBase.h"
#include "../../learnOpenGL/framework/behavior/event/base/TEventBehaviorBase.h"

namespace openGL::entity::property
{
  template <class TEntityProperty>
  class TEntityPropertyBase :
    public framework::property::TPropertyBase<TEntityProperty>
  {
  public:
    using Property = framework::property::TPropertyBase<TEntityProperty>;
    using PropertyBehavior = framework::property::behavior::TPropertyBehaviorBase<Property>;
    using EventBehaviorBase = framework::behavior::event::base::EventBehaviorBase;

    TEntityPropertyBase() : Property()
    {
    }

    TEntityPropertyBase(const std::shared_ptr<framework::property::PropertyHostBase>& p_property_host,
                        const TEntityProperty& property_value)
      : framework::property::TPropertyBase<TEntityProperty>(p_property_host, property_value)
    {
    }

    TEntityPropertyBase(const TEntityProperty& property_value)
      : Property(property_value),
        _pDefaultPropertyBehavior(std::make_shared<PropertyBehavior>(property_value, this))
    {
    }

    TEntityPropertyBase(const TEntityProperty& property_value, const std::optional<TEntityProperty>& min_value,
                        const std::optional<TEntityProperty>& max_value)
      : framework::property::TPropertyBase<TEntityProperty>(property_value, min_value, max_value),
        _pDefaultPropertyBehavior(std::make_shared<PropertyBehavior>(property_value, this))
    {
    }

    TEntityPropertyBase(const TEntityProperty& property_value, const std::optional<TEntityProperty>& default_value)
      : framework::property::TPropertyBase<TEntityProperty>(property_value, default_value),
        _pDefaultPropertyBehavior(std::make_shared<PropertyBehavior>(property_value, this))
    {
    }

    TEntityPropertyBase(const TEntityPropertyBase& other)
      : framework::property::TPropertyBase<TEntityProperty>(other)
    {
    }

    TEntityPropertyBase(TEntityPropertyBase&& other) noexcept
        : framework::property::TPropertyBase<TEntityProperty>(std::move(other)),
        _pDefaultPropertyBehavior(std::make_shared<PropertyBehavior>(this->property_value_, this))
    {
    }

    TEntityPropertyBase& operator=(const TEntityPropertyBase& other)
    {
      if (this == &other)
        return *this;
      framework::property::TPropertyBase<TEntityProperty>::operator =(other);
      return *this;
    }

    TEntityPropertyBase& operator=(TEntityPropertyBase&& other) noexcept
    {
      if (this == &other)
        return *this;
      framework::property::TPropertyBase<TEntityProperty>::operator =(std::move(other));
      return *this;
    }

    template <class TEvent>
    void AddEventBehavior(
      std::shared_ptr<TEvent> pEvent,
      const std::function<framework::property::behavior::tPropertyBehaviorData<Property>(
        const typename TEvent::event_data_type&)>& event_data_transform_handler)
    {
      if (!pEvent)
      {
        throw std::invalid_argument("Cannot register behavior for a null event");
      }

      auto eventBehavior =
        std::make_shared<framework::behavior::event::base::TEventBehaviorBase<
          typename TEvent::event_data_type, framework::property::behavior::tPropertyBehaviorData<Property>>>(
          _pDefaultPropertyBehavior, event_data_transform_handler);
      _event_behaviors_.emplace_back(eventBehavior);
      pEvent->register_subscriber(std::static_pointer_cast<
        framework::events::TEventSubscriberBase<typename TEvent::event_data_type>>(eventBehavior));
    }

  protected:
    std::shared_ptr<PropertyBehavior> _pDefaultPropertyBehavior;
    std::vector<std::shared_ptr<EventBehaviorBase>> _event_behaviors_;
  };
}
