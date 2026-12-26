#pragma once
#include <unordered_map>
#include <glm/glm.hpp>

#include "../../framework/property/TPropertyHostBase.h"
#include "../entity/property/TEntityPropertyBase.h"

namespace scene
{
	class EntityBase : public framework::TPropertyHostBase<EntityBase>
	{
	public:
		using PropertyString = framework::TPropertyBase<std::string>;
		using EntityPropertyFloat = TEntityPropertyBase<float>;
		using EntityProperty2Vec = TEntityPropertyBase<glm::vec2>;
		using EntityProperty3Vec = TEntityPropertyBase<glm::vec3>;
		using EntityProperty4Vec = TEntityPropertyBase<glm::vec4>;
		using EntityPropertyInt = TEntityPropertyBase<int>;
		using EntityPropertyBool = TEntityPropertyBase<bool>;

	protected:
		EntityBase()
		{
			EntityBase::initialize_entity_properties();
		}

		EntityBase(int id, std::string name)
		{
			EntityBase::initialize_entity_properties();
		}

		virtual void initialize_entity_properties()
		{
			_properties = {
				{"Id", std::make_shared<EntityPropertyInt>(0)},
				{"Name", std::make_shared<PropertyString>("N/A")},
				{"Position", std::make_shared<EntityProperty3Vec>(glm::vec3(0.0f, 0.0f, 0.0f))},
				{"Orientation", std::make_shared<EntityProperty3Vec>(glm::vec3(0.0f, 0.0f, 0.0f))},
				{"Scale", std::make_shared<EntityProperty3Vec>(glm::vec3(1.0f, 1.0f, 1.0f))}
			};
		}

		~EntityBase() override = default;

	public:
		auto Id() const {
			return get_property<EntityPropertyInt>("Id");
		}

		auto Orientation() const {
			return get_property<EntityProperty3Vec>("Orientation");
		}

		auto Name() const {
			return get_property<PropertyString>("Name");
		}

		auto Position() const {
			return get_property<EntityProperty3Vec>("Position");
		}

		auto Scale() const {
			return get_property<EntityProperty3Vec>("Scale");
		}
	};
}
