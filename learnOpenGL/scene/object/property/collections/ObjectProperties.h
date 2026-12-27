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
		using Base = framework::TPropertyHostBase<ObjectProperties>;

		// Constructor forwards args to CRTP hook
		ObjectProperties(unsigned int id, const std::string& name) : Base(id, name) {}

		virtual ~ObjectProperties() = default;

		// Override with exact signature needed
		void init_properties(unsigned int id, const std::string& name)
		{
			add_property("Id", PropertyId(id));
			add_property("Name", PropertyName(name));
		}

		auto Id() const { return get_property<PropertyId>("Id"); }
		auto Name() const { return get_property<PropertyName>("Name"); }
	};
}
