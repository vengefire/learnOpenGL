#pragma once

#include "../base/TEventBehaviorBase.h"

namespace framework
{
  template <class TEventData, class TBehaviorData>
  class TEventPropertyBehaviorBase :
    public framework::TEventBehaviorBase<TEventData, TBehaviorData>
  {
  };

}