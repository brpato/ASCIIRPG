#ifndef ASCIIRPG_QUEUE_H
#define ASCIIRPG_QUEUE_H

#include <queue>
#include <vector>
#include "Entity.h"

class EnemyQueue{
private:
    std::queue<std::vector<Entity*>> encounters;

public:
    void push(const std::vector<Entity*>& encounter){ encounters.push(encounter); }
    bool empty() const{ return encounters.empty(); }
    std::vector<Entity*> front() const{ return encounters.front(); }
    void pop(){ encounters.pop(); }
};

#endif
