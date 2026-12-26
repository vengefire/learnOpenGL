#pragma once
#include <memory>
#include <glm/detail/type_vec.hpp>
#include "EntityBase.h"

namespace scene
{
	class Transform : public framework::TPropertyHostBase<Transform>
	{
		Transform() = default;
		~Transform() = default;

		virtual void initialize_properties() override
		{
			_properties = {
				{"Position", std::make_shared<EntityProperty3Vec>(glm::vec3(0.0f, 0.0f, 0.0f))},
				{"Orientation", std::make_shared<EntityProperty3Vec>(glm::vec3(0.0f, 0.0f, 0.0f))},
				{"Scale", std::make_shared<EntityProperty3Vec>(glm::vec3(1.0f, 1.0f, 1.0f))}
			};
		}
	};
}
