#include <iostream>
#include <thread>
#include <chrono>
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
         << "---------------------------\n";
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
            cout << "Action: " << flush;
            string act;
            cin >> act;
            cout << "\033[8A\r\033[J";
            if(act == "attack") playerAct = current->entity->attack(*(current->next->entity));
            displayBattleStats(player, enemy, playerAct, enemyAct);
            cout << flush;
        }
        else{
            this_thread::sleep_for(chrono::milliseconds(500));
            enemyAct = current->entity->attack(*(current->next->entity));
            cout << "\033[7A\r\033[J";
        }
        if(current->next->entity->hp <= 0){
            cout << current->entity->name << " won!";
            break;
        }
        current = current->next;
    }
}

int main(){
    cout << "Press Enter to start...";
    cin.get();
    Entity player = {"br", 1000, 10};
    Entity enemy = {"meimei", 31, 10};

    LinkedList battleOrder;
    battleOrder.insertEnd(&player);
    battleOrder.insertEnd(&enemy);
    startBattle(battleOrder);

    cout << "\nPress Enter to exit...";
    cin.ignore();
    cin.get();
    return 0;
}