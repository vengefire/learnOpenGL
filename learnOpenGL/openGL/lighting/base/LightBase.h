#pragma once
#include "../../entity/EntityBase.h"

namespace scene
{
  class LightBase : public EntityBase
  {
  public:
    LightBase() = default;
    ~LightBase() override = default;
  };
}
