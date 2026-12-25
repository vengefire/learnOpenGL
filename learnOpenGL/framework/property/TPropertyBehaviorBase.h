#pragma once
#include <memory>

#include "../behavior/base/TBehaviorBase.h"

namespace framework::property::behavior
{
  enum E_PROPERTY_BEHAVIOR_TYPE
  {
    ePropertyBehaviorTypeSet,
    ePropertyBehaviorTypeAdd,
    ePropertyBehaviorTypeDeduct,
    // ePropertyBehaviorTypeProduct,
    // ePropertyBehaviorTypeDivision,
    ePropertyBehaviorTypeReset,
    ePropertyBehaviorTypeIgnore
  };

  template <class TProperty>
  struct tPropertyBehaviorData : framework::behavior::base::BehaviorDataBase
  {
    tPropertyBehaviorData(const TProperty& value, E_PROPERTY_BEHAVIOR_TYPE behavior_type)
      : type(behavior_type),
        pValue(std::make_shared<TProperty>(value))
    {
    }

    E_PROPERTY_BEHAVIOR_TYPE type; // Type of property behavior
    std::shared_ptr<TProperty> pValue; // Value associated with the behavior
  };

  // Base class for property behaviors
  template <class TProperty>
  class TPropertyBehaviorBase : public framework::behavior::base::TBehaviorBase<tPropertyBehaviorData<TProperty>>
  {
  public:
    TPropertyBehaviorBase(const TProperty& default_value, TProperty* pProperty)
      : _default_value(default_value),
        _pProperty(pProperty)
    {
    }

    TPropertyBehaviorBase() = default;
    // Virtual methods to be overridden by derived classes for specific behaviors
    void executeBehavior(std::shared_ptr<framework::behavior::base::BehaviorDataBase> pData) override
    {
      auto typed = std::static_pointer_cast<tPropertyBehaviorData<TProperty>>(pData);
      switch (typed->type)
      {
      case ePropertyBehaviorTypeAdd:
        applyAddBehavior(*typed->pValue);
        break;
      case ePropertyBehaviorTypeDeduct:
        applyRemoveBehavior(*typed->pValue);
        break;
      case ePropertyBehaviorTypeSet:
        applySetBehavior(*typed->pValue);
        break;
      // case ePropertyBehaviorTypeProduct:
      //   applyProductBehavior(*data.pValue);
      //   break;
      // case ePropertyBehaviorTypeDivision:
      //   applyDivisionBehavior(*data.pValue);
      //   break;
      case ePropertyBehaviorTypeReset:
        applyResetBehavior();
        break;
      case ePropertyBehaviorTypeIgnore:
        // Do nothing
        break;
      }
    }

    virtual void applySetBehavior(TProperty& value)
    {
      *_pProperty = value.PropertyValue; // Set the orientation property to the new value
    }

    virtual void applyAddBehavior(TProperty& value)
    {
      *_pProperty += value.PropertyValue; // Add the value to the current orientation property
    }

    virtual void applyRemoveBehavior(TProperty& value)
    {
      *_pProperty -= value.PropertyValue;
    }

    /*virtual void applyProductBehavior(const EntityPropertyOrientation& value)
    {
      _pOrientation_property->PropertyValue *= value.PropertyValue; // Remove the value from the current orientation property
    }
    virtual void applyDivisionBehavior(const EntityPropertyOrientation& value)
    {
      _pOrientation_property->PropertyValue /= value.PropertyValue; // Remove the value from the current orientation property
    }*/

    virtual void applyResetBehavior()
    {
      *_pProperty = _default_value; // Reset the orientation property to the specified value
    }

  protected:
    TProperty _default_value; // Default value for the orientation property
    TProperty* _pProperty;
  };

  template <class T>
  auto add(T value)
  {
      return tPropertyBehaviorData<TPropertyBase<T>>(
          TPropertyBase<T>(std::move(value)), ePropertyBehaviorTypeAdd);
  }

  template <class T>
  auto deduct(T value)
  {
      return tPropertyBehaviorData<TPropertyBase<T>>(
          TPropertyBase<T>(std::move(value)), ePropertyBehaviorTypeDeduct);
  }

  template <class T>
  auto set(T value)
  {
      return tPropertyBehaviorData<TPropertyBase<T>>(
          TPropertyBase<T>(std::move(value)), ePropertyBehaviorTypeSet);
  }

  template <class T>
  auto reset(T value)
  {
      return tPropertyBehaviorData<TPropertyBase<T>>(
          TPropertyBase<T>(std::move(value)), ePropertyBehaviorTypeReset);
  }

  template <class T>
  auto ignore(T value)
  {
      return tPropertyBehaviorData<TPropertyBase<T>>(
          TPropertyBase<T>(std::move(value)), ePropertyBehaviorTypeIgnore);
  }
}
