#pragma once
#include <glm/detail/type_vec.hpp>
#include <glm/detail/type_vec3.hpp>
#include "../../../framework/TEventReactivePropertyBase.h"

namespace scene
{
	// PropertyPosition is a base class for entities that have a position in 3D space.
	class PropertyPosition :
		public TEventReactivePropertyBase<glm::vec3>
	{
	public:
		PropertyPosition() = default;

		PropertyPosition(const glm::vec3& position)
			: TEventReactivePropertyBase(position)
		{
		}

		PropertyPosition(float x, float y, float z)
			: TEventReactivePropertyBase(glm::vec3(x, y, z))
		{
		}
	};
}
