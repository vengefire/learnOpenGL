#pragma once
#include <memory>
#include <stdexcept>
#include <string_view>
#include <unordered_map>
#include <type_traits>
#include "PropertyBase.h"

namespace framework
{
    template <typename TProp>
    class PropertyProxy {
        std::shared_ptr<TProp> prop_;
    public:
        explicit PropertyProxy(std::shared_ptr<TProp> prop) : prop_(std::move(prop)) {}

        [[nodiscard]] TProp& operator*() { return *prop_; }
        [[nodiscard]] TProp* operator->() { return prop_.get(); }
        [[nodiscard]] const TProp& operator*() const { return *prop_; }
        [[nodiscard]] const TProp* operator->() const { return prop_.get(); }

        PropertyProxy& operator=(const TProp& value) { if (prop_) *prop_ = value; return *this; }
        PropertyProxy& operator=(TProp&& value) { if (prop_) *prop_ = std::move(value); return *this; }
    };

    class PropertyHostBase
    {
    public:
        virtual ~PropertyHostBase() = default;

        template <typename TProp>
        [[nodiscard]] std::shared_ptr<TProp> add_property(const std::string& name, TProp value)
            requires std::derived_from<TProp, PropertyBase>
        {
            auto prop = std::make_shared<TProp>(std::move(value));
            _properties[name] = prop;
            return prop;
        }

        template <typename TProp>
        [[nodiscard]] PropertyProxy<TProp> get_property(const std::string& name) const
            requires std::derived_from<TProp, PropertyBase>
        {
            auto it = _properties.find(name);
            if (it == _properties.end())
                throw std::out_of_range("Property not found: " + std::string(name));

            auto typed = std::dynamic_pointer_cast<TProp>(it->second);
            if (!typed)
                throw std::invalid_argument("Type mismatch for: " + std::string(name));

            return PropertyProxy<TProp>(typed);
        }

        template <typename TProp>
        void set_property(const std::string& name, const TProp& value)
            requires std::derived_from<TProp, PropertyBase>
        {
            get_property<TProp>(name) = value;
        }

    protected:
        std::unordered_map<std::string, std::shared_ptr<PropertyBase>> _properties;
    };
}