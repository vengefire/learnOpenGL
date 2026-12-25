#pragma once

#include <functional>

#include "EventBehaviorBase.h"
#include "../../../events/TEventSubscriberBase.h"
#include "../../base/TBehaviorBase.h"

namespace framework
{
  template <class TEventData, class TBehaviorData>
  class TEventBehaviorBase :
    virtual public EventBehaviorBase,
    virtual public TEventSubscriberBase<TEventData>
  {
  public:
    TEventBehaviorBase() = default;

    TEventBehaviorBase(const std::shared_ptr<TBehaviorBase<TBehaviorData>>& p_behavior,
                       const std::function<TBehaviorData(const TEventData&)>& event_data_transform_handler)
      : _pBehavior(p_behavior),
        _event_data_transform_handler(event_data_transform_handler)
    {
    }

    void handle_event(std::shared_ptr<EventDataBase> pEventData) override
    {
      TEventSubscriberBase<TEventData>::handle_event(pEventData);
    }

    void handle_event(std::shared_ptr<TEventData> pEventData) override
    {
      _pBehavior->executeBehavior(std::make_shared<TBehaviorData>(_event_data_transform_handler(*pEventData)));
    }

  protected:
    std::shared_ptr<TBehaviorBase<TBehaviorData>> _pBehavior;
    std::function<TBehaviorData(const TEventData&)> _event_data_transform_handler;
  };
}
