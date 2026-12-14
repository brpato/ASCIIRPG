#include <iostream>
#include "Entity.h"
#include "LinkedList.h"
#include "Art.h"

using namespace std;

void startBattle(LinkedList& battleOrder){
    Entity* player = battleOrder.getHead()->entity;
    Entity* enemy = battleOrder.getHead()->next->entity;
    Node* current = battleOrder.getHead();
    while(player->hp > 0 && enemy->hp > 0){
        if(current->entity == player){
            string act;
            cin >> act;
            if(act == "attack") current->entity->attack(*(current->next->entity));
        }
        else current->entity->attack(*(current->next->entity));
        if(current->next->entity->hp <= 0){
            cout << current->entity->name << " won!";
            break;
        }
        current = current->next;
    }
}

int main(){
    Entity player = {"br", 1000, 10};
    Entity enemy = {"hi", 11, 10};

    LinkedList battleOrder;
    battleOrder.insertEnd(&player);
    battleOrder.insertEnd(&enemy);
    startBattle(battleOrder);

    return 0;
}