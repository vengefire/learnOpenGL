#pragma once
#include "PropertyHostBase.h"

namespace framework
{
	// CRTP base: enables static polymorphism if you ever need it
	template <class TDerived>
	class TPropertyHostBase : public PropertyHostBase
	{
	public:
		// C++20 deducing new constructor: forwards any args to derived
		template <typename... T>
		TPropertyHostBase(T&&... args)
		{
			static_cast<TDerived*>(this)->init_properties(std::forward<T>(args)...);
		}
		// Forward to derived for static casting if needed
		TDerived* derived() { return static_cast<TDerived*>(this); }
		const TDerived* derived() const { return static_cast<const TDerived*>(this); }
	protected:
		// Default hook: empty for classes that don't need initialization
		template <typename... T>
		void init_properties(T&&... args) {}
	};
}
