#pragma once
#include "behavior/event/property/TEventPropertyBehavior.h"
#include "property/TPropertyBehaviorBase.h"

namespace framework
{
  template <class TEventData, class TProperty>
  class TEventPropertyBehavior :
    public framework::TEventBehaviorBase<TEventData, framework::tPropertyBehaviorData<TProperty>>,
    public framework::TPropertyBehaviorBase<TProperty>
  {
  public:
    TEventPropertyBehavior(
      const std::shared_ptr<framework::TBehaviorBase<framework::tPropertyBehaviorData<TProperty>>>& p_behavior,
      const std::function<framework::tPropertyBehaviorData<TProperty>(const TEventData&)>& event_data_transform_handler,
      const TProperty& default_value, 
      const std::shared_ptr<TProperty>& pProperty)
      : framework::TEventBehaviorBase<TEventData, framework::tPropertyBehaviorData<TProperty>>(p_behavior, event_data_transform_handler),
        framework::TPropertyBehaviorBase<TProperty>(default_value, pProperty)
    {
    }

    void executeBehavior(
      const std::shared_ptr<framework::tPropertyBehaviorData<TProperty>>& pData) override
    {
      framework::TPropertyBehaviorBase<TProperty>::executeBehavior(pData);
    }
  };
}
