#include "attribute_manager.h"
#include <iostream>
#include <memory>

AttributeManager::AttributeManager() : attributeRegistry(AttributeRegistry::Get())
{
}

AttributeManager::AttributeManager(ModifierManager modifierManager)
: attributeRegistry(AttributeRegistry::Get()),modifierManager(std::move(modifierManager))
{

}

float AttributeManager::getAttributeValue(const std::string &ID)
{
    auto it = AttributeDatas.find(ID);
    if (it == AttributeDatas.end())
    {
        std::cout << "[AttributeManager]: " << ID << "没有实例化的AttributeData!" << std::endl;
        return 0.0f;
    }
    auto& data = it->second;

    calculateAttributeValue(ID);

    return data.CurrentValue;
}

void AttributeManager::initAttribute(const std::string &ID)
{
    auto& metaMap = attributeRegistry.getAttributeMetaMap();
    auto it = metaMap.find(ID);
    if (it == metaMap.end())
    {
        std::cout << "[AttributeManager]: " << ID << "没有注册AttributeMeta!" << std::endl;
        return;
    }
    AttributeMeta meta = it->second;
    AttributeData data = AttributeData();
    data.isPercent = meta.isPercent;
    data.maxValue = meta.maxValue;
    data.minValue = meta.minValue;
    data.display_name = meta.displayName;
    AttributeDatas[ID] = data;
}

void AttributeManager::initAttribute(bool (*filter)(std::string))
{
    auto &metaMap = attributeRegistry.getAttributeMetaMap();
    for (const auto &pair : metaMap)
    {
        AttributeMeta meta = pair.second;
        std::string id = pair.first;
        if (!filter(id))
            continue;
        AttributeData data = AttributeData();
        data.isPercent = meta.isPercent;
        data.maxValue = meta.maxValue;
        data.minValue = meta.minValue;
        data.display_name = meta.displayName;
        AttributeDatas[id] = data;
    }
}

ModifierManager &AttributeManager::getModifierManager()
{
   return modifierManager;
}

void AttributeManager::calculateAttributeValue(const std::string &ID)
{
    auto it = AttributeDatas.find(ID);
    if(it == AttributeDatas.end())
    {
        std::cout << "[AttributeManager]: " << ID << "没有注册AttributeData!" << std::endl;
        return;
    }
    
    float value = it->second.BaseValue;
    float calculateValue = modifierManager.calculateModifierValue(ID,value);
    it->second.CurrentValue = calculateValue;
}

AttributeManager *Attribute::initAttributeManager(ModifierProcessor *&&processorPtr)
{
    std::unique_ptr<ModifierProcessor> modProcessorPtr(processorPtr);
    ModifierManager modifierManager(std::move(modProcessorPtr));
    AttributeManager * attrMgr  =  new AttributeManager(std::move(modifierManager));
    return attrMgr;
}

AttributeManager *Attribute::initAttributeManager()
{
    return new AttributeManager();
    
}
