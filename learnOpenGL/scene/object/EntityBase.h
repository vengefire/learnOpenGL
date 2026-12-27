#pragma once
#include <unordered_map>
#include <glm/glm.hpp>

#include "../../framework/property/TPropertyHostBase.h"
#include "../../framework/TEventReactivePropertyBase.h"

namespace scene
{
	class EntityBase : public framework::TPropertyHostBase<EntityBase>
	{
	protected:
		EntityBase()
		{
			EntityBase::initialize_properties();
		}

		EntityBase(int id, std::string name)
		{
			EntityBase::initialize_properties();
		}

		virtual void initialize_properties()
		{
			_properties = {
				{"Id", std::make_shared<framework::EventPropertyInt>(0)},
				{"Name", std::make_shared<framework::PropertyString>("N/A")},
				{"Position", std::make_shared<framework::EventProperty3Vec>(glm::vec3(0.0f, 0.0f, 0.0f))},
				{"Orientation", std::make_shared<framework::EventProperty3Vec>(glm::vec3(0.0f, 0.0f, 0.0f))},
				{"Scale", std::make_shared<framework::EventProperty3Vec>(glm::vec3(1.0f, 1.0f, 1.0f))}
			};
		}

		~EntityBase() override = default;

	public:
		auto Id() const {
			return get_property<framework::EventPropertyInt>("Id");
		}

		auto Orientation() const {
			return get_property<framework::EventProperty3Vec>("Orientation");
		}

		auto Name() const {
			return get_property<framework::PropertyString>("Name");
		}

		auto Position() const {
			return get_property<framework::EventProperty3Vec>("Position");
		}

		auto Scale() const {
			return get_property<framework::EventProperty3Vec>("Scale");
		}
	};
}
