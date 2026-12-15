#include <iostream>
#include <thread>
#include <chrono>
#include "Entity.h"
#include "LinkedList.h"
#include "Art.h"

using namespace std;

void displayBattleStats(Entity* p, Entity* e, string pAct, string eAct){
    cout << "---------------------------\n"
         << p->name << ": " << p->hp << "HP | ATK: " << p->atk << "\n"
         << e->name << ": " << e->hp << "HP | ATK: " << e->atk << "\n"
         << "---------------------------\n"
         << pAct << '\n'
         << eAct << '\n'
         << "---------------------------\n";
}

void pTurn(Entity* p, Entity* e, string& pAct, const string& eAct, int& healCharges){
    vector<string> actions = {"attack", "defend"};
    if(healCharges > 0) actions.push_back("heal");
    displayBattleStats(p, e, pAct, eAct);
    for(const auto & a : actions){
        cout << "[" << a;
        if(a == "heal") cout << ": " << healCharges << " left";
        cout << "]";
        if(a != actions.back()) cout << " | ";
    }
    cout << "\nAction: " << flush;
    string act;
    cin >> act;
    auto it = std::find(actions.begin(), actions.end(), act);
    while(it == actions.end() || (act == "heal" && healCharges <= 0)){
        cout << "\033[1A\r\033[JInvalid";
        if(act == "heal") cout << ", out of heals";
        cout << ". Try again: ";
        cin >> act;
        it = std::find(actions.begin(), actions.end(), act);
    }
    cout << "\033[9A\r\033[J";

    if(act == "attack") pAct = p->attack(*e);
    else if(act == "defend") pAct = p->defend();
    else if(act == "heal" && healCharges > 0){
        pAct = p->heal();
        healCharges--;
    }

    displayBattleStats(p, e, pAct, eAct);
    cout << flush;
}

void eTurn(Entity* p, Entity* e, string& eAct){
    this_thread::sleep_for(chrono::milliseconds(1000));
    eAct = e->attack(*p);
    cout << "\033[7A\r\033[J";
}

void startBattle(LinkedList& battleOrder){
    int healCharges = 3;

    Entity* player = battleOrder.getHead()->entity;
    Entity* enemy = battleOrder.getHead()->next->entity;
    Node* current = battleOrder.getHead();
    string playerAct = "waiting...", enemyAct = "waiting...";
    spawnEnemy(enemy->name);
    while(player->hp > 0 && enemy->hp > 0){
        if(current->entity == player) pTurn(player, enemy, playerAct, enemyAct, healCharges);
        else eTurn(player, enemy, enemyAct);
        current = current->next;
    }
    if(player->hp > 0) cout << "You WON!";
    else cout << "You lost :(";
}

int main(){
    cout << "Please maximize your terminal and avoid scrolling\n\nEnter name: ";
    string name;
    cin >> name;
    cin.get();
    cout << "\033[3A\r\033[J";
    Entity player = {name, 100, 10};
    Entity enemy = {"meimei", 90, 10};

    LinkedList battleOrder;
    battleOrder.insertEnd(&player);
    battleOrder.insertEnd(&enemy);
    startBattle(battleOrder);

    cout << "\nPress Enter to exit...";
    cin.ignore();
    cin.get();
    return 0;
}