#pragma once
#include <glm/detail/type_vec.hpp>
#include <glm/vec3.hpp>
#include <glm/vec2.hpp>
#include <glm/detail/type_vec4.hpp>

#include "../../../scene/entity/property/EntityPropertyColor.h"
#include "../../../scene/entity/property/EntityPropertyNormal.h"
#include "../../../scene/entity/property/EntityPropertyPosition.h"
#include "property/VertexBasePropertyTexelCoordinates.h"

namespace scene
{
  class VertexBase
  {
  public:
    VertexBase(const EntityPropertyPosition& position)
      : position_(position)
    {
    }

    VertexBase(const float& x, const float& y, const float& z)
      : position_(glm::vec3(x, y, z))
    {
    }

    VertexBase(const float& x, const float& y, const float& z, const float& u, const float& v)
      : position_(glm::vec3(x, y, z)),
        texture_coordinates_(glm::vec2(u, v))
    {
    }

    VertexBase(const float& x, const float& y, const float& z, const float& u, const float& v, const float& nx, const float& ny, const float& nz)
      : position_(glm::vec3(x, y, z)),
        texture_coordinates_(glm::vec2(u, v)),
        normal_(glm::vec3(nx, ny, nz))
    {
    }

    VertexBase(const EntityPropertyPosition& position,
      const EntityPropertyColor& color)
      : position_(position),
        color_(color)
    {
    }

    VertexBase(const EntityPropertyPosition& position,
      const EntityPropertyColor& color,
      const VertexBasePropertyTexelCoordinates& texture_coordinates)
      : position_(position),
        color_(color),
        texture_coordinates_(texture_coordinates)
    {
    }

    VertexBase(const EntityPropertyPosition& position,
      const VertexBasePropertyTexelCoordinates& texture_coordinates)
      : position_(position),
        texture_coordinates_(texture_coordinates)
    {
    }

  protected:
    EntityPropertyPosition position_;
    EntityPropertyNormal normal_;
    EntityPropertyColor color_;
    VertexBasePropertyTexelCoordinates texture_coordinates_;

  public:
    [[nodiscard]] EntityPropertyPosition get_position() const
    {
      return position_;
    }

    void set_position(const EntityPropertyPosition& position)
    {
      position_ = position;
    }

    __declspec(property(get = get_position, put = set_position)) EntityPropertyPosition Position;

    [[nodiscard]] EntityPropertyNormal get_normal() const
    {
      return normal_;
    }

    void set_normal(const EntityPropertyNormal& normal)
    {
      normal_ = normal;
    }

    __declspec(property(get = get_normal, put = set_normal)) EntityPropertyNormal Normal;

    [[nodiscard]] EntityPropertyColor get_color() const
    {
      return color_;
    }

    void set_color(const EntityPropertyColor& color)
    {
      color_ = color;
    }

    __declspec(property(get = get_color, put = set_color)) EntityPropertyColor Color;

    [[nodiscard]] VertexBasePropertyTexelCoordinates get_texture_coordinates() const
    {
      return texture_coordinates_;
    }

    void set_texture_coordinates(const VertexBasePropertyTexelCoordinates& texture_coordinates)
    {
      texture_coordinates_ = texture_coordinates;
    }

    __declspec(property(get = get_texture_coordinates, put = set_texture_coordinates)) VertexBasePropertyTexelCoordinates TextureCoordinates;
  };
}
