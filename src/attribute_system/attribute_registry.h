#pragma once
#include <string>
#include <unordered_map>

struct AttributeMeta
{
    float maxValue;
    float minValue;
    std::string displayName;
    // 是否为百分比数值
    bool isPercent;
};

class AttributeRegistry
{
private:
    AttributeRegistry() = default;
    std::unordered_map<std::string, AttributeMeta> attributeMetaMap;

public:
    // TODO:  线程安全?
    static AttributeRegistry &Get()
    {
        static AttributeRegistry Instance;
        return Instance;
    }
    AttributeRegistry(const AttributeRegistry &other) = delete;
    AttributeRegistry &operator=(const AttributeRegistry &other) = delete;

    bool registerAttribute(std::string ID, const AttributeMeta &meta);
    const AttributeMeta *getAttributeMeta(std::string ID) const;
    const std::unordered_map<std::string, AttributeMeta>& getAttributeMetaMap() const;
    // debug
    void printAttributeMeta() const;
};
