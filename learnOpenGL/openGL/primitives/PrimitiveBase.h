#pragma once
#include "../mesh/base/MeshBase.h"
#include "../../scene/entity/property/EntityPropertyDimensions.h"

namespace scene
{
  class PrimitiveBase
  {
  public:
    PrimitiveBase(const EntityPropertyDimensions& dimensions) : dimensions_(dimensions)
    {
    }

    PrimitiveBase() = default;
    virtual ~PrimitiveBase() = default;

  protected:
    virtual MeshBase generate_primitive_mesh() = 0;
    MeshBase mesh_;
    std::vector<VertexBase> _vertices;
    std::vector<unsigned int> _indices;

  public:
    [[nodiscard]] MeshBase& mesh()
    {
      return mesh_;
    }

    void set_mesh(const MeshBase& mesh)
    {
      mesh_ = mesh;
    }

    __declspec(property(get = mesh, put = set_mesh)) MeshBase Mesh;

  protected:
    EntityPropertyDimensions dimensions_;

    [[nodiscard]] EntityPropertyDimensions dimensions() const
    {
      return dimensions_;
    }

    void set_dimensions(const EntityPropertyDimensions& dimensions)
    {
      dimensions_ = dimensions;
    }

    __declspec(property(get = dimensions, put = set_dimensions)) EntityPropertyDimensions Dimensions;
  };
}
