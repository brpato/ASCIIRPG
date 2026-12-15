#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

#include "Art.h"
#include "Entity.h"
#include "LinkedList.h"
#include "Queue.h"

using namespace std;

void clearScreen(){
    cout << "\033[2J\033[H";
}

bool enemiesRemain(const vector<Entity*>& enemies){
    for(Entity* enemy : enemies){
        if(enemy->hp > 0){
            return true;
        }
    }

    return false;
}

void displayBattleStats(
    Entity* player,
    const vector<Entity*>& enemies,
    const string& playerAct,
    const vector<string>& enemyActs
){
    cout << "---------------------------\n"
         << player->name << ": "
         << player->hp << "HP | ATK: "
         << player->atk << "\n";

    for(size_t i = 0; i < enemies.size(); i++){
        cout << enemies[i]->name << ": "
             << enemies[i]->hp << "HP | ATK: "
             << enemies[i]->atk;

        if(enemies[i]->hp <= 0){
            cout << " [DEFEATED]";
        }

        cout << "\n";
    }

    cout << "---------------------------\n"
         << playerAct << "\n";

    for(const string& action : enemyActs){
        cout << action << "\n";
    }

    cout << "---------------------------\n";
}

void playerTurn(
    Entity* player,
    const vector<Entity*>& enemies,
    string& playerAct,
    const vector<string>& enemyActs,
    int& healCharges
){
    vector<string> actions = {"attack", "defend"};

    if(healCharges > 0){
        actions.push_back("heal");
    }

    while(true){
        clearScreen();

        displayBattleStats(
            player,
            enemies,
            playerAct,
            enemyActs
        );

        cout << "Actions: [attack] [defend]";

        if(healCharges > 0){
            cout << " [heal: "
                 << healCharges
                 << " left]";
        }

        cout << "\nAction: " << flush;

        string action;
        cin >> action;

        if(find(
            actions.begin(),
            actions.end(),
            action
        ) == actions.end()){
            cout << "Invalid action. Try again.\n";
            this_thread::sleep_for(
                chrono::milliseconds(700)
            );
            continue;
        }

        if(action == "attack"){
            vector<int> livingTargets;

            for(size_t i = 0; i < enemies.size(); i++){
                if(enemies[i]->hp > 0){
                    livingTargets.push_back(
                        static_cast<int>(i)
                    );
                }
            }

            int target = livingTargets.front();

            if(livingTargets.size() > 1){
                cout << "\nChoose a target:\n";

                for(int index : livingTargets){
                    cout << index + 1
                         << ". "
                         << enemies[index]->name
                         << "\n";
                }

                cout << "Target number: " << flush;

                while(
                    !(cin >> target) ||
                    target < 1 ||
                    target > static_cast<int>(
                        enemies.size()
                    ) ||
                    enemies[target - 1]->hp <= 0
                ){
                    cin.clear();
                    cin.ignore(10000, '\n');

                    cout << "Invalid target. Try again: "
                         << flush;
                }

                target--;
            }

            playerAct =
                player->attack(*enemies[target]);
        }
        else if(action == "defend"){
            playerAct = player->defend();
        }
        else if(action == "heal"){
            playerAct = player->heal();
            healCharges--;
        }

        return;
    }
}

void enemyTurn(
    Entity* player,
    Entity* enemy,
    string& enemyAct
){
    this_thread::sleep_for(
        chrono::milliseconds(700)
    );

    enemyAct = enemy->attack(*player);
}

bool fight(
    Entity& player,
    const vector<Entity*>& enemies
){
    int healCharges = 3;

    player.hp = player.maxHP;
    player.defending = false;

    for(Entity* enemy : enemies){
        enemy->defending = false;
    }

    // The queue controls the encounter order.
    // The linked list controls the turn order.
    LinkedList battleOrder;

    battleOrder.insertEnd(&player);

    for(Entity* enemy : enemies){
        battleOrder.insertEnd(enemy);
    }

    vector<string> enemyActs(
        enemies.size(),
        "waiting..."
    );

    string playerAct = "waiting...";

    Node* current = battleOrder.getHead();

    while(
        player.hp > 0 &&
        enemiesRemain(enemies)
    ){
        if(current->entity == &player){
            playerTurn(
                &player,
                enemies,
                playerAct,
                enemyActs,
                healCharges
            );
        }
        else if(current->entity->hp > 0){
            for(size_t i = 0; i < enemies.size(); i++){
                if(enemies[i] == current->entity){
                    enemyTurn(
                        &player,
                        enemies[i],
                        enemyActs[i]
                    );
                    break;
                }
            }
        }

        current = current->next;
    }

    clearScreen();

    displayBattleStats(
        &player,
        enemies,
        playerAct,
        enemyActs
    );

    return player.hp > 0;
}

void transitionTo(
    const string& defeated,
    const string& next
){
    clearScreen();

    cout << defeated
         << " has been defeated!\n\n"
         << "Here comes the next opponent...\n"
         << flush;

    this_thread::sleep_for(
        chrono::milliseconds(1200)
    );

    clearScreen();

    cout << next
         << " enters the battle!\n"
         << flush;

    this_thread::sleep_for(
        chrono::milliseconds(1200)
    );
}

int main(){
    cout << "Maximize terminal for a better experience!!\n\n "
         << "Enter name: ";

    string name;
    cin >> name;

    Entity player = {
        name,
        100,
        10
    };

    Entity meimei = {
        "meimei",
        90,
        10
    };

    Entity monkey = {
        "monkey",
        90,
        10
    };

    Entity rabid = {
        "rabid",
        90,
        10
    };

    Entity dom = {
        "dom",
        90,
        10
    };

    Entity darwin = {
        "darwin",
        90,
        10
    };

    Entity gumball = {
        "gumball",
        90,
        10
    };

    EnemyQueue encounterQueue;

    encounterQueue.push({&meimei});
    encounterQueue.push({&monkey});
    encounterQueue.push({&rabid});

    encounterQueue.push({
        &dom,
        &darwin,
        &gumball
    });

    while(!encounterQueue.empty()){
        vector<Entity*> encounter =
            encounterQueue.front();

        clearScreen();

        if(encounter.size() == 1){
            cout << "Oh no, I think I heard a rustling?... "
                 << encounter.front()->name
                 << "!\n";

            spawnEnemy(
                encounter.front()->name
            );
        }
        else{
            cout << "DOM HAS ARRIVED WITH "
                 << "DARWIN AND GUMBALL!\n"
                 << "You must defeat all three "
                 << "to win.\n\n";

            spawnEnemy("gumball");
            spawnEnemy("dom");
            spawnEnemy("darwin");

            cout << "Dom, Darwin, and Gumball "
                 << "are ready to fight!\n";

            this_thread::sleep_for(
                chrono::milliseconds(1200)
            );
        }

        if(!fight(player, encounter)){
            cout << "You lost :(\n";
            cout << "\nPress Enter to exit...";

            cin.ignore(10000, '\n');
            cin.get();

            return 0;
        }

        string defeated =
            encounter.front()->name;

        encounterQueue.pop();

        if(!encounterQueue.empty()){
            vector<Entity*> nextEncounter =
                encounterQueue.front();

            string next;

            if(nextEncounter.size() == 1){
                next =
                    nextEncounter.front()->name;
            }
            else{
                next =
                    "the final boss battle";
            }

            transitionTo(
                defeated,
                next
            );
        }
        else{
            cout << "You defeated Dom, Darwin, "
                 << "and Gumball! YOU WON!\n";
        }
    }

    cout << "\nPress Enter to exit...";

    cin.ignore(10000, '\n');
    cin.get();

    return 0;
}
