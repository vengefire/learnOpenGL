#pragma once
#include <glm/detail/type_vec.hpp>

#include "TEventReactivePropertyBase.h"

namespace scene
{
  class EntityPropertyColor :
    public TEventReactivePropertyBase<glm::vec4>
  {
  public:
    EntityPropertyColor() = default;
    EntityPropertyColor(const glm::vec4& color) : TEventReactivePropertyBase(color)
    {
    }

    float R()
    {
      return PropertyValue.x;
    }

    float G()
    {
      return PropertyValue.y;
    }

    float B()
    {
      return PropertyValue.z;
    }

    float A()
    {
      return PropertyValue.w;
    }
  };
}
