#ifndef ASCIIRPG_ENTITY_H
#define ASCIIRPG_ENTITY_H

#include <iostream>
#include <string>

struct Entity{
    std::string name;
    int hp;
    int atk;

    void attack(Entity& target){
        target.hp -= atk;
        std::cout << target.name << " took " << atk << " dmg!\n";
    }
};

#endif
