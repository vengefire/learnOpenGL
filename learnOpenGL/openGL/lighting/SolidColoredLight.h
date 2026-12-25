#pragma once
#include "../entity/property/EntityPropertyColor.h"
#include "base/LightModelBase.h"

namespace openGL
{
  class SolidColoredLight :
    public LightModelBase
  {
  public:
    SolidColoredLight(const EntityPropertyColor& color, const MeshBase& mesh, const std::shared_ptr<ShaderProgram>& shader,
      const std::shared_ptr<CameraBase>& camera)
      : LightModelBase(mesh, shader, camera)
        , color_(color)
    {
    }

    ~SolidColoredLight() override = default;

  protected:
    glm::mat4 calculate_translation() override;

    EntityPropertyColor color_{ glm::vec4(1.0f, 1.0f, 1.0f, 1.0f) };

  public:
    [[nodiscard]] EntityPropertyColor color() const
    {
      return color_;
    }

    void set_color(const EntityPropertyColor& color)
    {
      color_ = color;
    }

    __declspec(property(get = color, put = set_color)) EntityPropertyColor Color;
  };

  inline glm::mat4 SolidColoredLight::calculate_translation()
  {
    return LightModelBase::calculate_translation();
  }
}
