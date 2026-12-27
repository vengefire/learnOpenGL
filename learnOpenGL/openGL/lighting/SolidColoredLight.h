#pragma once
#include "../../scene/entity/property/PropertyColor.h"
#include "base/LightModelBase.h"

namespace scene
{
  class SolidColoredLight :
    public LightModelBase
  {
  public:
    SolidColoredLight(const PropertyColor& color, const MeshBase& mesh, const std::shared_ptr<ShaderProgram>& shader)
      : LightModelBase(mesh, shader), color_(color)
    {
    }

    ~SolidColoredLight() override = default;

  protected:
    glm::mat4 calculate_translation() override;

    PropertyColor color_{ glm::vec4(1.0f, 1.0f, 1.0f, 1.0f) };

  public:
    [[nodiscard]] PropertyColor color() const
    {
      return color_;
    }

    void set_color(const PropertyColor& color)
    {
      color_ = color;
    }

    __declspec(property(get = color, put = set_color)) PropertyColor Color;
  };

  inline glm::mat4 SolidColoredLight::calculate_translation()
  {
    return LightModelBase::calculate_translation();
  }
}
