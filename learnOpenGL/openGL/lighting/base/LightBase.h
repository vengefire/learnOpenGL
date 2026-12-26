#pragma once
#include "../../../scene/entity/EntityBase.h"

namespace scene
{
  class LightBase : public EntityBase
  {
  public:
    LightBase() = default;
    ~LightBase() override = default;
  };
}
