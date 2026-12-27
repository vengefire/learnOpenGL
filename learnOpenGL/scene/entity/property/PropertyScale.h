#pragma once
#include <glm/detail/type_vec.hpp>
#include <glm/detail/type_vec3.hpp>

#include "../../../framework/TEventReactivePropertyBase.h"

namespace scene
{
	class PropertyScale : public TEventReactivePropertyBase<glm::vec3>
	{
	public:
		PropertyScale() = default;

		PropertyScale(const glm::vec3& scale)
			: TEventReactivePropertyBase<glm::vec3>(scale)
		{
		}
	};
}
