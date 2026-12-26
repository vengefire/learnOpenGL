#pragma once
#include <memory>

#include "../shaders/ShaderProgram.h"
#include "../mesh/base/MeshBase.h"
#include "../textures/TextureBase.h"

namespace openGL
{
  class ModelBase
  {
  public:
    ModelBase() = default;
    ModelBase(MeshBase mesh, const std::shared_ptr<ShaderProgram>& shader_program);
    void renderModel(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);

  protected:
    virtual ~ModelBase();

    unsigned int vao_id_ = 0, vbo_id_ = 0, ebo_id_ = 0;
    std::shared_ptr<ShaderProgram> shader_program_;
    MeshBase mesh_;
    std::vector<std::shared_ptr<TextureBase>> textures_;

    virtual glm::mat4 calculate_translation() = 0;

    // REFACTOR
  public:
    void set_texture_from_file(const std::string& textureFilePath, bool flip_vertically = true);
    void set_texture(const std::shared_ptr<TextureBase>& texture);

    [[nodiscard]] MeshBase mesh() const
    {
      return mesh_;
    }

    __declspec(property(get = mesh, put = set_mesh)) MeshBase Mesh;

    [[nodiscard]] std::shared_ptr<ShaderProgram> shader_program() const
    {
      return shader_program_;
    }

    void set_shader_program(const std::shared_ptr<ShaderProgram>& shader_program)
    {
      shader_program_ = shader_program;
    }

    __declspec(property(get = shader_program, put = set_shader_program)) std::shared_ptr<ShaderProgram> ModelShaderProgram;

  private:
    void initialize_buffers();
    void upload_vertex_data();
    void configure_vertex_attributes();
    void upload_indices_data();
    void set_mesh(const MeshBase& mesh);
  };
}
