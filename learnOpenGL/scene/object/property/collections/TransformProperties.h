#pragma once
#include <memory>
#include <glm/detail/type_vec.hpp>

#include "../../../../framework/property/TPropertyHostBase.h"
#include "../PropertyPosition.h"
#include "../PropertyOrientation.h"
#include "../PropertyScale.h"

namespace scene
{
	class TransformProperties : public framework::TPropertyHostBase<TransformProperties>
	{
	public:
		TransformProperties(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f),
		                    glm::vec3 orientation = glm::vec3(0.0f, 0.0f, 0.0f),
		                    glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f))
		{
			initialize_properties(position, orientation, scale);
		}

		void initialize_properties() override
		{
			initialize_properties({0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f});
		}

		void initialize_properties(glm::vec3 position, glm::vec3 orientation, glm::vec3 scale)
		{
			add_property("Position", PropertyPosition(position));
			add_property("Orientation", PropertyOrientation(orientation));
			add_property("Scale", PropertyScale(scale));
		}

		auto Position() const
		{
			return get_property<PropertyPosition>("Position");
		}

		auto Orientation() const
		{
			return get_property<PropertyOrientation>("Orientation");
		}

		auto Scale() const
		{
			return get_property<PropertyScale>("Scale");
		}
	};
}
