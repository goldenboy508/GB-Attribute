#include <iostream>
#include "src/attribute_system/attribute_registry.h"
#include "src/attribute_system/attribute_manager.h"

int main(int, char**){
   AttributeRegistry& attributeRegistry = AttributeRegistry::Get();
   attributeRegistry.registerAttribute("攻击力",AttributeMeta(5 , 0 , "攻击力" , false));
   
   AttributeManager* attrmgrPtr = Attribute::initAttributeManager(new DefaultModifierProcessor());
   attrmgrPtr->initAttribute("攻击力");

   ModifierPtr addMod = std::make_shared<AddModifier>();
   addMod->sourceTag = "test";
   addMod->value = 5.0f;

   ModifierPtr mulMod = std::make_shared<MulModifier>();
   mulMod->sourceTag = "test";
   mulMod->value = 0.5f;

   ModifierPtr mulMod1 = std::make_shared<MulModifier>();
   mulMod1->sourceTag = "test";
   mulMod1->value = 0.1f;

   ModifierPtr addMod1 = std::make_shared<AddModifier>();
   addMod1->sourceTag = "test1";
   addMod1->value = 3.0f;




   attrmgrPtr->getModifierManager().addModifier("攻击力",addMod);
   attrmgrPtr->getModifierManager().addModifier("攻击力",mulMod);
   
   attrmgrPtr->getModifierManager().addModifier("攻击力",mulMod1);

   attrmgrPtr->getModifierManager().addModifier("攻击力",addMod1);
   float value = attrmgrPtr->getAttributeValue("攻击力");

   std::cout << "攻击力: " << value << std::endl;

   attrmgrPtr->getModifierManager().removeModifier("攻击力","test1");

   value = attrmgrPtr->getAttributeValue("攻击力");

   std::cout << "攻击力: " << value << std::endl;

   delete attrmgrPtr;
}
