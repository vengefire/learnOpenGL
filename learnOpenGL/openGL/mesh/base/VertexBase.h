#pragma once
#include <glm/detail/type_vec.hpp>
#include <glm/vec3.hpp>
#include <glm/vec2.hpp>
#include <glm/detail/type_vec4.hpp>

#include "../../../scene/entity/property/PropertyColor.h"
#include "../../../scene/entity/property/PropertyNormal.h"
#include "../../../scene/entity/property/PropertyPosition.h"
#include "property/VertexBasePropertyTexelCoordinates.h"

namespace scene
{
  class VertexBase
  {
  public:
    VertexBase(const PropertyPosition& position)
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

    VertexBase(const PropertyPosition& position,
      const PropertyColor& color)
      : position_(position),
        color_(color)
    {
    }

    VertexBase(const PropertyPosition& position,
      const PropertyColor& color,
      const VertexBasePropertyTexelCoordinates& texture_coordinates)
      : position_(position),
        color_(color),
        texture_coordinates_(texture_coordinates)
    {
    }

    VertexBase(const PropertyPosition& position,
      const VertexBasePropertyTexelCoordinates& texture_coordinates)
      : position_(position),
        texture_coordinates_(texture_coordinates)
    {
    }

  protected:
    PropertyPosition position_;
    PropertyNormal normal_;
    PropertyColor color_;
    VertexBasePropertyTexelCoordinates texture_coordinates_;

  public:
    [[nodiscard]] PropertyPosition get_position() const
    {
      return position_;
    }

    void set_position(const PropertyPosition& position)
    {
      position_ = position;
    }

    __declspec(property(get = get_position, put = set_position)) PropertyPosition Position;

    [[nodiscard]] PropertyNormal get_normal() const
    {
      return normal_;
    }

    void set_normal(const PropertyNormal& normal)
    {
      normal_ = normal;
    }

    __declspec(property(get = get_normal, put = set_normal)) PropertyNormal Normal;

    [[nodiscard]] PropertyColor get_color() const
    {
      return color_;
    }

    void set_color(const PropertyColor& color)
    {
      color_ = color;
    }

    __declspec(property(get = get_color, put = set_color)) PropertyColor Color;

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
