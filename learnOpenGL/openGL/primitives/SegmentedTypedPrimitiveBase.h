#pragma once
#include "TypedPrimitiveBase.h"

namespace openGL
{
  template <class TDerived>
  class SegmentedTypedPrimitiveBase : public TypedPrimitiveBase<TDerived>
  {
  public:
    SegmentedTypedPrimitiveBase(const EntityPropertyDimensions& dimensions,
                                const EntityPropertyDimensions& segments)
      : TypedPrimitiveBase<TDerived>(dimensions)
    {
      Segments = segments;
    }

  protected:
    EntityPropertyDimensions segments_;

    [[nodiscard]] EntityPropertyDimensions segments() const
    {
      return segments_;
    }

    void set_segments(const EntityPropertyDimensions& segments)
    {
      segments_ = segments;
    }

    __declspec(property(get = segments, put = set_segments)) EntityPropertyDimensions Segments;
  };
}
