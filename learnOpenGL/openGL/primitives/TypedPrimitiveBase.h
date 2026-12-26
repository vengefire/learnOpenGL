#pragma once

#include "PrimitiveBase.h"
#include "../../scene/entity/property/EntityPropertyDimensions.h"
#include "../learnOpenGL/openGL/mesh/base/VertexBase.h"
#include "../mesh/base/MeshBase.h"

namespace scene
{
  template <class TDerived>
  class TypedPrimitiveBase : public PrimitiveBase
  {
  public:
    TypedPrimitiveBase(const EntityPropertyDimensions& dimensions)
      : PrimitiveBase(dimensions)
    {
    }

    ~TypedPrimitiveBase() override = default;

    const MeshBase& Generate()
    {
      Mesh = generate_primitive_mesh();
      return Mesh;
    }

    static TDerived& generate_primitive(TDerived& primitive)
    {
      primitive.Generate();
      return primitive;
    }
  };
}
