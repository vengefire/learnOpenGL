#pragma once
#include "../../../events/EventSubscriberBase.h"

namespace framework
{
  class EventBehaviorBase : public EventSubscriberBase
  {
  public:
    EventBehaviorBase() = default;
    virtual ~EventBehaviorBase() = default;
  };

}
