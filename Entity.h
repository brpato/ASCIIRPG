#ifndef ASCIIRPG_ENTITY_H
#define ASCIIRPG_ENTITY_H

#include <iostream>
#include <string>

struct Entity{
    std::string name;
    int hp;
    int atk;

    std::string attack(Entity& target){
        target.hp -= atk;
        if(target.hp <= 0) target.hp = 0;
        return target.name + " took " + std::to_string(atk) + " dmg!";
    }
};

#endif
