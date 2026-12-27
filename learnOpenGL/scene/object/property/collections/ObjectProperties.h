#pragma once
#include <memory>

#include "../../../../framework/property/TPropertyHostBase.h"
#include "../PropertyId.h"
#include "../PropertyName.h"

namespace scene
{
	class ObjectProperties : public framework::TPropertyHostBase<ObjectProperties>
	{
	public:
		ObjectProperties(const unsigned int& id, const std::string& name)
		{
			initialize_properties(id, name);
		}

		virtual void initialize_properties() override
		{
			throw std::runtime_error("ObjectProperties::initialize_properties() not implemented");
		}

		void initialize_properties(const unsigned int& id, const std::string& name)
		{
			add_property("Id", PropertyId(id));
			add_property("Name", PropertyName(name));
		}
	};
}
