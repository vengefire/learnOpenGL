#pragma once
#include <glm/detail/type_vec.hpp>
#include <glm/detail/type_vec3.hpp>
#include "TEventReactivePropertyBase.h"

namespace scene
{
  // EntityPropertyPosition is a base class for entities that have a position in 3D space.
  class EntityPropertyPosition :
    public TEventReactivePropertyBase<glm::vec3>
  {
  public:
    EntityPropertyPosition() = default;
    EntityPropertyPosition(const glm::vec3& position)
      : TEventReactivePropertyBase(position)
    {
    }
    EntityPropertyPosition(float x, float y, float z)
      : TEventReactivePropertyBase(glm::vec3(x, y, z))
    {
    }
  };
}
