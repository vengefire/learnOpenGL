#pragma once

#include "../../../framework/property/TPropertyBase.h"

namespace scene
{
	class PropertyId :
		public framework::TPropertyBase<unsigned int>
	{
	public:
		PropertyId() = default;

		PropertyId(const unsigned int& property_value)
			: TPropertyBase(property_value)
		{
		}
	};
}
