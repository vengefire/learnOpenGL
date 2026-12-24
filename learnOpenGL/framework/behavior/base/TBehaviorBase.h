#pragma once

#include "BehaviorBase.h"

namespace framework::behavior::base
{
  template <class TBehaviorData>
  class TBehaviorBase : public BehaviorBase
  {
  public:
    virtual void executeBehavior(std::shared_ptr<BehaviorDataBase> pData) override
    {
      this->executeBehavior(std::static_pointer_cast<TBehaviorData>(pData));
    }
  };
}
