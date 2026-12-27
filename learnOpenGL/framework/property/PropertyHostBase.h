#pragma once
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include "PropertyBase.h"

namespace framework
{
	template <typename T>
	class PropertyProxy {
		std::shared_ptr<T> prop_;
	public:
		explicit PropertyProxy(std::shared_ptr<T> prop) : prop_(std::move(prop)) {}
		[[nodiscard]] operator T() const { return prop_ ? prop_->get_value() : T{}; }
		PropertyProxy& operator=(const T& value) { if (prop_) *prop_ = value; return *this; }
		T* operator->() { return prop_.get(); }
	};

	class PropertyHostBase
	{
	public:
		virtual ~PropertyHostBase() = default;

		virtual void initialize_properties() = 0;

		template <typename T>
		[[nodiscard]] PropertyProxy<T> get_property(const std::string& name) const
		{
			auto it = _properties.find(name);
			if (it == _properties.end()) throw std::out_of_range("Property not found : [" + name + "]");
			auto typed = std::dynamic_pointer_cast<T>(it->second);
			if (!typed) throw std::invalid_argument("Property found but type mismatch : [" + name + "]");
			return PropertyProxy<T>(typed);
		}
		template <typename T>
		void set_property(const std::string& name, const T& value)
		{
			auto it = _properties.find(name);
			if (it == _properties.end()) throw std::out_of_range("Property not found : [" + name + "]");
			auto typed = std::dynamic_pointer_cast<T>(it->second);
			if (!typed) throw std::invalid_argument("Property found but type mismatch : [" + name + "]");
			*typed = value;
		}

	protected:
		template <typename T>
		std::shared_ptr<T> add_property(const std::string& name, T&& value)
		{
			auto prop = std::make_shared<T>(std::forward<T>(value));
			_properties[name] = prop;
			return prop;
		}

		std::unordered_map<std::string, std::shared_ptr<PropertyBase>> _properties;
	};
}
