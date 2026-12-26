#include "LightModelBase.h"

#include <glm/gtc/matrix_transform.hpp>

namespace openGL
{
	class CameraBase;

	LightModelBase::LightModelBase(
    const MeshBase& mesh,
    const std::shared_ptr<ShaderProgram>& shader) : ModelBase(mesh, shader)
  {
  }

  LightModelBase::LightModelBase(const ModelBase& model) : ModelBase(model)
  {
  }

  LightModelBase::~LightModelBase()
  {
  }

  glm::mat4 LightModelBase::calculate_translation()
  {
    auto trans = glm::mat4(1.0f);
    // Apply translation
    trans = glm::translate(trans, Position->PropertyValue);
    // Apply orientation
    trans = glm::rotate(trans, glm::radians(Orientation->PropertyValue.x), glm::vec3(1.0, 0.0, 0.0));
    trans = glm::rotate(trans, glm::radians(Orientation->PropertyValue.y), glm::vec3(0.0, 1.0, 0.0));
    trans = glm::rotate(trans, glm::radians(Orientation->PropertyValue.z), glm::vec3(0.0, 0.0, 1.0));
    // Apply Scaling
    trans = glm::scale(trans, Scale->PropertyValue);
    return trans;
  }
}
