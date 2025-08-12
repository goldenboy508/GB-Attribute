#pragma once
#include <string>
#include <unordered_map>
#include <functional>
#include "attribute_registry.h"
#include "modifier_manager.h"


class AttributeManager;
namespace Attribute
{
    AttributeManager* initAttributeManager(ModifierProcessor *&& processorPtr);
    AttributeManager* initAttributeManager();
}

//存储实例化attribute的信息
struct AttributeData
{
    std::string  display_name;
    float BaseValue = 0.0 ;
    float CurrentValue = 0.0 ;
    float maxValue = -FLT_MAX;
    float minValue = FLT_MAX;
    bool isPercent = false;

    //是否需要重新计算,缓存计算值
    bool needCalc = true;
};


class AttributeManager
{
private:
    std::unordered_map<std::string,AttributeData> AttributeDatas;
    AttributeRegistry& attributeRegistry;
    ModifierManager modifierManager;

    void calculateAttributeValue(const std::string& ID);
public:
    AttributeManager();
    AttributeManager(ModifierManager modifierManager);
    ~AttributeManager() = default;

    float getAttributeValue(const std::string& ID);
    void initAttribute(const std::string& ID);
    void initAttribute(bool(*filter)(std::string));

    ModifierManager& getModifierManager();
    
};

