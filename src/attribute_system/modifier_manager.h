#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>
#include <memory>
struct Modifier;
using ModifierPtr =  std::shared_ptr<Modifier>;

struct Modifier
{
    float value;
    std::string sourceTag;
    std::vector<std::string> selfTags;
    std::vector<std::string> requireTags;
    virtual ~Modifier() = default;
};

struct AddModifier : public Modifier
{
    
};

struct MulModifier : public Modifier
{
    
};

struct ModifierGroup
{
    float totalValue;
    std::function<float(float)> calculateFun;
};

class ModifierProcessor
{
public:
    virtual std::vector<ModifierGroup> process(const std::vector<ModifierPtr> &modifiers) = 0;
    virtual ~ModifierProcessor() = default;
};

class DefaultModifierProcessor : public ModifierProcessor
{
public:
    virtual std::vector<ModifierGroup> process(const std::vector<ModifierPtr> &modifiers) override;
};
class UndefaultModifierProcessor : public ModifierProcessor
{
public:
    virtual std::vector<ModifierGroup> process(const std::vector<ModifierPtr> &modifiers) override;
};

class ModifierManager
{
private:
    std::unordered_map<std::string, std::vector<ModifierPtr>> attrModifiers;
    std::unique_ptr<ModifierProcessor> modifierProcessor;

public:
    ModifierManager(std::unique_ptr<ModifierProcessor> modifierProcessor);
    ModifierManager() = default;


    float calculateModifierValue(const std::string &ID , float value);
    void addModifier(const std::string &ID, const ModifierPtr modifierPtr);
    bool removeModifier(const std::string &ID, const std::string &source);
};