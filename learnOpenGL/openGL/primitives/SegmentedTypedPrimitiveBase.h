#pragma once
#include "TypedPrimitiveBase.h"

namespace scene
{
  template <class TDerived>
  class SegmentedTypedPrimitiveBase : public TypedPrimitiveBase<TDerived>
  {
  public:
    SegmentedTypedPrimitiveBase(const PropertyDimensions& dimensions,
                                const PropertyDimensions& segments)
      : TypedPrimitiveBase<TDerived>(dimensions)
    {
      Segments = segments;
    }

  protected:
    PropertyDimensions segments_;

    [[nodiscard]] PropertyDimensions segments() const
    {
      return segments_;
    }

    void set_segments(const PropertyDimensions& segments)
    {
      segments_ = segments;
    }

    __declspec(property(get = segments, put = set_segments)) PropertyDimensions Segments;
  };
}
