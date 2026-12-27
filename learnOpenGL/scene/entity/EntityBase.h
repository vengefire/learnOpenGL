#pragma once
#include <unordered_map>
#include <glm/glm.hpp>

#include "../../framework/property/TPropertyHostBase.h"
#include "../entity/property/TEventReactivePropertyBase.h"

namespace scene
{
	class EntityBase : public framework::TPropertyHostBase<EntityBase>
	{
	public:
		using PropertyString = framework::TPropertyBase<std::string>;
		using EventPropertyFloat = TEventReactivePropertyBase<float>;
		using EventProperty2Vec = TEventReactivePropertyBase<glm::vec2>;
		using EventProperty3Vec = TEventReactivePropertyBase<glm::vec3>;
		using EventProperty4Vec = TEventReactivePropertyBase<glm::vec4>;
		using EventPropertyInt = TEventReactivePropertyBase<int>;
		using EventPropertyBool = TEventReactivePropertyBase<bool>;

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
				{"Id", std::make_shared<EventPropertyInt>(0)},
				{"Name", std::make_shared<PropertyString>("N/A")},
				{"Position", std::make_shared<EventProperty3Vec>(glm::vec3(0.0f, 0.0f, 0.0f))},
				{"Orientation", std::make_shared<EventProperty3Vec>(glm::vec3(0.0f, 0.0f, 0.0f))},
				{"Scale", std::make_shared<EventProperty3Vec>(glm::vec3(1.0f, 1.0f, 1.0f))}
			};
		}

		~EntityBase() override = default;

	public:
		auto Id() const {
			return get_property<EventPropertyInt>("Id");
		}

		auto Orientation() const {
			return get_property<EventProperty3Vec>("Orientation");
		}

		auto Name() const {
			return get_property<PropertyString>("Name");
		}

		auto Position() const {
			return get_property<EventProperty3Vec>("Position");
		}

		auto Scale() const {
			return get_property<EventProperty3Vec>("Scale");
		}
	};
}
