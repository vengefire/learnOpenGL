#pragma once
#include "LightBase.h"
#include "../../model/ModelBase.h"

namespace openGL
{
  class LightModelBase :
      public LightBase,
      public ModelBase
  {
    public:
    LightModelBase(const MeshBase& mesh, const std::shared_ptr<ShaderProgram>& shader, const std::shared_ptr<CameraBase>& camera);
    LightModelBase(const ModelBase& model);
    ~LightModelBase() override;

  protected:
    virtual glm::mat4 calculate_translation() override;
  };
}
