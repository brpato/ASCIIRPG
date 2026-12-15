#ifndef ASCIIRPG_ENTITY_H
#define ASCIIRPG_ENTITY_H

#include <iostream>
#include <string>

struct Entity{
    std::string name;
    int maxHP, hp, atk;
    bool defending = false;

    Entity(std::string n, int h, int a)
        : name(n), maxHP(h), hp(h), atk(a) {}

    std::string attack(Entity& target){
        int dmg = atk;
        if(target.defending) dmg = atk / 2;
        target.hp -= dmg;
        if(target.hp <= 0) target.hp = 0;
        return name + " dealt " + std::to_string(dmg) + " dmg to " + target.name + "!";
    }

    std::string defend(){
        defending = true;
        return name + " defends...";
    }

    std::string heal(){
        int gain = maxHP / 5;
        if(hp + gain >= maxHP) gain = maxHP - hp;
        hp += gain;
        return name + " healed " + std::to_string(gain) + " HP!";
    }
};

#endif
