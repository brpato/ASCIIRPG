//
// Created by bryan on 12/15/2026.
//

#ifndef ASCIIRPG_ENEMIES_H
#define ASCIIRPG_ENEMIES_H

#include "Entity.h"
#include <unordered_map>

inline const std::unordered_map<std::string, Entity> enemies = {
    //{"cat", Entity("cat", 50, 10)},
    {"meimei", Entity("meimei", 50, 10)},
    {"monkey", Entity("monkey", 50, 10)},
    {"rabid", Entity("rabid", 50, 10)}
    //{"grub", Entity("grub", 50, 10)}
};

#endif //ASCIIRPG_ENEMIES_H
