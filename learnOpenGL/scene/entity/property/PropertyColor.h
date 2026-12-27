#pragma once
#include <glm/detail/type_vec.hpp>

#include "../../../framework/TEventReactivePropertyBase.h"

namespace scene
{
  class PropertyColor :
    public framework::TEventReactivePropertyBase<glm::vec4>
  {
  public:
    PropertyColor() = default;
    PropertyColor(const glm::vec4& color) : framework::TEventReactivePropertyBase<glm::vec4>(color)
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
