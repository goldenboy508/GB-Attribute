#include "attribute_registry.h"
#include <iostream>

bool AttributeRegistry::registerAttribute(std::string ID, const AttributeMeta& meta)
{
    auto it = attributeMetaMap.find(ID);

    if(it != attributeMetaMap.end()){
        std::cout << "该ID:" << ID << "已被注册" << std::endl;
        return false;
    }

    attributeMetaMap[ID] = meta;
    return true;
}

const AttributeMeta *AttributeRegistry::getAttributeMeta(std::string ID) const
{
    auto it = attributeMetaMap.find(ID);
    
    return it != attributeMetaMap.end() ? &it->second : nullptr;
   
}

const std::unordered_map<std::string, AttributeMeta> &AttributeRegistry::getAttributeMetaMap() const
{
    return attributeMetaMap;
}

void AttributeRegistry::printAttributeMeta() const
{
    if(attributeMetaMap.empty())
    {
        std::cout << "AttributeMetaMap is empty" << std::endl;
    }
    for(const auto& it : attributeMetaMap)
    {
        std::cout << it.first << ": "<<it.second.displayName << std::endl;
    }
}
