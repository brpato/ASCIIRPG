#include <iostream>
#include "Entity.h"
#include "LinkedList.h"

#include "Art.h"

using namespace std;

void displayBattleStats(Entity* p, Entity* e, string pAct, string eAct){
    cout << "---------------------------\n"
         << p->name << ": " << p->hp << "HP\n"
         << e->name << ": " << e->hp << "HP\n"
         << "---------------------------\n"
         << pAct << '\n'
         << eAct << '\n'
         << "---------------------------\n"
         << "Action: " << flush;
}

void startBattle(LinkedList& battleOrder){
    Entity* player = battleOrder.getHead()->entity;
    Entity* enemy = battleOrder.getHead()->next->entity;
    Node* current = battleOrder.getHead();
    string playerAct = "waiting...", enemyAct = "waiting...";
    spawnEnemy(enemy->name);
    while(player->hp > 0 && enemy->hp > 0){
        if(current->entity == player){
            displayBattleStats(player, enemy, playerAct, enemyAct);
            string act;
            cin >> act;
            cout << "\033[8A\r\033[J";
            if(act == "attack") playerAct = current->entity->attack(*(current->next->entity));
        }
        else enemyAct = current->entity->attack(*(current->next->entity));
        if(current->next->entity->hp <= 0){
            cout << current->entity->name << " won!";
            break;
        }
        current = current->next;
    }
}

int main(){
    Entity player = {"br", 1000, 10};
    Entity enemy = {"meimei", 31, 10};

    LinkedList battleOrder;
    battleOrder.insertEnd(&player);
    battleOrder.insertEnd(&enemy);
    startBattle(battleOrder);

    return 0;
}