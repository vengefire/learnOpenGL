#pragma once
#include <glm/detail/type_vec.hpp>
#include <glm/vec3.hpp>

#include "TEventReactivePropertyBase.h"

namespace scene
{
  class EntityPropertyNormal : public TEventReactivePropertyBase<glm::vec3>
  {
  public:
    EntityPropertyNormal() = default;
    EntityPropertyNormal(const glm::vec3& property_value)
      : TEventReactivePropertyBase(property_value)
    {
    }

    float x()
    {
      return PropertyValue.x;
    }

    float y()
    {
      return PropertyValue.y;
    }

    float z()
    {
      return PropertyValue.z;
    }

    __declspec(property(get = x)) float X;
    __declspec(property(get = y)) float Y;
    __declspec(property(get = z)) float Z;
  };
}
