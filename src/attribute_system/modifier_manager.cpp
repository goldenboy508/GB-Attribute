#include "modifier_manager.h"
#include <iostream>
#include <algorithm>

std::vector<ModifierGroup> DefaultModifierProcessor::process(const std::vector<ModifierPtr> &modifiers)
{
    std::vector<ModifierGroup> modifierGroups;
    modifierGroups.push_back(ModifierGroup());
    modifierGroups.push_back(ModifierGroup());
    for (const auto &modifier : modifiers)
    {
        //加法修改器
        if (typeid(*modifier) == typeid(AddModifier))
        {
          ModifierGroup& modifierGroup = modifierGroups[0];
          if(!modifierGroup.calculateFun)
          {
            //初始化计算逻辑
            modifierGroup.calculateFun = [&modifierGroup] (float value) -> float{
                return value + modifierGroup.totalValue;
            };
          }
          modifierGroup.totalValue += modifier->value;
        }

        //乘法法修改器
        if(typeid(*modifier) == typeid(MulModifier))
        {
            ModifierGroup& modifierGroup = modifierGroups[1];
          if(!modifierGroup.calculateFun)
          {
            modifierGroup.calculateFun = [&modifierGroup] (float value) -> float{
                return value * (1 + modifierGroup.totalValue);
            };
          }
          modifierGroup.totalValue += modifier->value;
        }
    }
    return modifierGroups;
}
std::vector<ModifierGroup> UndefaultModifierProcessor::process(const std::vector<ModifierPtr> &modifiers)
{
   std::vector<ModifierGroup> modifierGroups;
    modifierGroups.push_back(ModifierGroup());
    modifierGroups.push_back(ModifierGroup());
    for (const auto &modifier : modifiers)
    {
        //加法修改器
        if (typeid(*modifier) == typeid(AddModifier))
        {
          ModifierGroup& modifierGroup = modifierGroups[1];
          if(!modifierGroup.calculateFun)
          {
            //初始化计算逻辑
            modifierGroup.calculateFun = [&modifierGroup] (float value) -> float{
                return value + modifierGroup.totalValue;
            };
          }
          modifierGroup.totalValue += modifier->value;
        }

        //乘法法修改器
        if(typeid(*modifier) == typeid(MulModifier))
        {
        
            ModifierGroup& modifierGroup = modifierGroups[0];
          if(!modifierGroup.calculateFun)
          {
            modifierGroup.calculateFun = [&modifierGroup] (float value) -> float{
                return value * (1 + modifierGroup.totalValue);
            };
          }
          modifierGroup.totalValue += modifier->value;
        }
    }
    return modifierGroups;
}
ModifierManager::ModifierManager(std::unique_ptr<ModifierProcessor> modifierProcessor) : modifierProcessor(std::move(modifierProcessor))
{

}

float ModifierManager::calculateModifierValue(const std::string &ID , float value)
{

    //初始化modifierProcessor
    if(modifierProcessor == nullptr)
    {
        modifierProcessor = std::make_unique<DefaultModifierProcessor>();
    }

    const auto& modifiers  = attrModifiers[ID];
    std::vector<ModifierGroup> modifierGroups = modifierProcessor->process(modifiers);

    //计算修改后的值
    for(const auto& modifierGroup : modifierGroups)
    {
        if(!modifierGroup.calculateFun)
        {
            std::cout << "function : nullptr" << std::endl;
            continue;
        }
        value =  modifierGroup.calculateFun(value);
    }

    return value;
}

void ModifierManager::addModifier(const std::string &ID, const ModifierPtr modifierPtr)
{
    if(modifierPtr == nullptr )
    {
        return;
    }
    auto& modifiers  = attrModifiers[ID];
    modifiers.push_back(modifierPtr);
}

bool ModifierManager::removeModifier(const std::string &ID, const std::string &source)
{
    auto& modifiers  = attrModifiers[ID];
    auto it = std::remove_if(modifiers.begin(),modifiers.end(),[&source] (ModifierPtr modifier) -> bool {
       return modifier->sourceTag == source;
    });

    //如果没有删除元素就返回false
    if(it == modifiers.end())
    {
         return false;
    }

    modifiers.erase(it , modifiers.end());
    return true;
}


