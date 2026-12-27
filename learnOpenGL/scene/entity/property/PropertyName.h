#pragma once
#include <string>

#include "../../../framework/property/TPropertyBase.h"

namespace scene
{
	class PropertyName :
		public framework::TPropertyBase<std::string>
	{
	public:
		PropertyName() = default;

		PropertyName(const std::string& property_value)
			: TPropertyBase<std::string>(property_value)
		{
		}

		~PropertyName() override = default;
	};
}
