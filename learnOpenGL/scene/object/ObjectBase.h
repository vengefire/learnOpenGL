#pragma once

#include "property/collections/ObjectProperties.h"

namespace scene
{
	class ObjectBase
	{
	public:
		ObjectBase(const unsigned int& id, const std::string& name) 
			: _objectProperties(id, name)
		{
		}
	
		const ObjectProperties& Properties() const { return _objectProperties; }

	protected:
		ObjectProperties _objectProperties;
	};
}
