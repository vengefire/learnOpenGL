#pragma once
#include <memory>
#include <string>

#include "PropertyBase.h"

namespace framework::property
{
	class PropertyHostBase
	{
	public:
		virtual ~PropertyHostBase() = default;

	protected:
		template <typename T>
		std::shared_ptr<T> add_property(const std::string& name, T&& value)
		{
			auto prop = std::make_shared<T>(std::forward<T>(value));
			_properties[name] = prop;
			return prop;
		}

		std::map<std::string, std::shared_ptr<PropertyBase>> _properties;
	};
}
