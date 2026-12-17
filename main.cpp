#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>
#include <unordered_map>
#include <vector>
#include <random>

#include "AttackGraph.h"
#include "Art.h"
#include "Entity.h"
#include "LinkedList.h"
#include "Queue.h"
#include "Enemies.h"
#include "Leaderboard.h"

using namespace std;

using EnemyAttackGraphs = unordered_map<string, AttackGraph>;

struct EnemyCombatState{
    bool chargePending = false;
    AttackMove chargedAttack{"",0,false};
};

EnemyAttackGraphs createEnemyAttackGraphs(){
    EnemyAttackGraphs graphs;

    // Chances are percentages and must total 100 for each enemy.
    graphs["meimei"].addAttack({"Paws at you",9}, 60);
    graphs["meimei"].addAttack({"Pounce",14,true}, 30);
    graphs["meimei"].addAttack({"Hiss!!",7}, 10);

    graphs["monkey"].addAttack({"Thinks of clever attack",8}, 50);
    graphs["monkey"].addAttack({"BANANA RAMPAGE",12}, 35);
    graphs["monkey"].addAttack({"Wacks you with tail",16,true}, 15);

    graphs["rabid"].addAttack({"Bites",11}, 55);
    graphs["rabid"].addAttack({"Scratch",15,true}, 30);
    graphs["rabid"].addAttack({"GOES RABID!!",8}, 15);

    graphs["dom"].addAttack({"Throws PEZ",14}, 50);
    graphs["dom"].addAttack({"Assigns final project last min...",20,true}, 30);
    graphs["dom"].addAttack({"POWER OF DATA STRUCTURES",10}, 20);

    graphs["darwin"].addAttack({"Panic slap",10}, 50);
    graphs["darwin"].addAttack({"Trash-Talk duel",13}, 35);
    graphs["darwin"].addAttack({"The towel whip",17,true}, 15);

    graphs["gumball"].addAttack({"Cute combo attack",10}, 50);
    graphs["gumball"].addAttack({"Dodgeball",14}, 35);
    graphs["gumball"].addAttack({"Slapstick KO",18,true}, 15);

    return graphs;
}

void clearScreen(){
}

void waitForEnter(){
    cout << "Press Enter to continue..." << flush;
    cin.ignore(10000, '\n');
    cin.get();
    cout << "\033[1A\r\033[J";
}

bool enemiesRemain(const vector<Entity *> &enemies){
    for(Entity* enemy: enemies){
        if(enemy->hp > 0) return true;
    }

    return false;
}

void displayBattleStats(
    Entity* player,
    const vector<Entity *> &enemies,
    const string &playerAct,
    const vector<string> &enemyActs
){
    cout << "---------------------------\n"
            << player->name << ": "
            << player->hp << "HP | ATK: "
            << player->atk << "\n";

    for(size_t i = 0; i < enemies.size(); i++){
        cout << enemies[i]->name << ": "
                << enemies[i]->hp
                << "HP | ATK: "
                << enemies[i]->atk;

        if(enemies[i]->hp <= 0){
            cout << " [DEFEATED]";
        }

        cout << "\n";
    }

    cout << "---------------------------\n"
            << playerAct << "\n";

    for(const string &action: enemyActs){
        cout << action << "\n";
    }

    cout << "---------------------------\n";
}

void playerTurn(
    Entity* player,
    const vector<Entity *> &enemies,
    string &playerAct,
    const vector<string> &enemyActs,
    int &healCharges
){
    vector<string> actions = {
        "attack",
        "defend"
    };

    if(healCharges > 0){
        actions.push_back("heal");
    }

    while(true){
        cout << "\033[u\033[J";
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

                for(int index: livingTargets){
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
        } else if(action == "defend"){
            playerAct = player->defend();
        } else{
            playerAct = player->heal();
            healCharges--;
        }

        cout << "\033[u\033[J";
        displayBattleStats(player, enemies, playerAct, enemyActs);
        cout << flush;
        return;
    }
}

void enemyTurn(
    Entity* player,
    Entity* enemy,
    string &enemyAct,
    const AttackGraph &attackGraph,
    EnemyCombatState &combatState
){
    this_thread::sleep_for(
        chrono::milliseconds(700)
    );

    AttackMove move;

    if(combatState.chargePending){
        // A charged attack is guaranteed to execute on this next turn.
        move = combatState.chargedAttack;
        combatState.chargePending = false;
    } else{
        move = attackGraph.chooseAttack();

        if(move.requiresCharge){
            combatState.chargePending = true;
            combatState.chargedAttack = move;
            enemyAct = enemy->name + " is charging "
                       + move.name + "!";
            return;
        }
    }

    int damage = move.damage;

    if(player->defending){
        damage /= 2;
    }

    player->hp = max(0, player->hp - damage);
    enemyAct = enemy->name + " used " + move.name
               + " and dealt " + to_string(damage)
               + " dmg to " + player->name + "!";
}

bool fight(
    Entity &player,
    const vector<Entity *> &enemies,
    const EnemyAttackGraphs &attackGraphs,
    int &totalScore
){
    int healCharges = 3;
    int turns = 0;

    player.hp = player.maxHP;
    player.defending = false;

    for(Entity* enemy: enemies){
        enemy->defending = false;
    }

    LinkedList battleOrder;

    battleOrder.insertEnd(&player);

    for(Entity* enemy: enemies){
        battleOrder.insertEnd(enemy);
    }

    vector<string> enemyActs(
        enemies.size(),
        "waiting..."
    );
    vector<EnemyCombatState> enemyCombatStates(enemies.size());

    string playerAct = "waiting...";
    Node* current = battleOrder.getHead();

    cout << "\033[s";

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
            turns++;
        } else if(current->entity->hp > 0){
            for(size_t i = 0; i < enemies.size(); i++){
                if(enemies[i] == current->entity){
                    enemyTurn(
                        &player,
                        enemies[i],
                        enemyActs[i],
                        attackGraphs.at(enemies[i]->name),
                        enemyCombatStates[i]
                    );

                    break;
                }
            }
        }

        current = current->next;
    }

    cout << "\033[u\033[J";
    displayBattleStats(
        &player,
        enemies,
        playerAct,
        enemyActs
    );
    totalScore += 200 - (turns * 2) - (player.maxHP - player.hp);
    return player.hp > 0;
}

void transitionTo(
    const string &defeated,
    const string &next
){
    cout << defeated
            << " has been defeated!\n\n\n\n"
            << "Oh no, I think I heard rustling?...\n\n\n"
            << flush;

    this_thread::sleep_for(
        chrono::milliseconds(1200)
    );

    cout << next
            << " enters the battle!\n"
            << flush;

    this_thread::sleep_for(
        chrono::milliseconds(1200)
    );
}

int main(){
    BST board;
    board.load();
    int totalScore = 0;
    cout << "Maximize terminal for a better experience!!\n"
            << "Enter name: ";

    string name;
    cin >> name;
    cout << "\033[2J\033[3J\033[1;1H";

    Entity player = {
        name,
        100,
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

    const EnemyAttackGraphs enemyAttackGraphs =
            createEnemyAttackGraphs();

    EnemyQueue encounterQueue;
    vector<string> pool;
    for(const auto &entry: enemies) pool.push_back(entry.first);
    shuffle(pool.begin(), pool.end(), mt19937(random_device{}()));
    vector<Entity> selected;
    for(int i = 0; i < 3; i++) selected.push_back(enemies.at(pool[i]));
    for(auto &entry: selected) encounterQueue.push({&entry});

    encounterQueue.push({
        &dom,
        &darwin,
        &gumball
    });

    while(!encounterQueue.empty()){
        vector<Entity *> encounter =
                encounterQueue.front();

        if(encounter.size() == 1){
            cout << "The next opponent is "
                    << encounter.front()->name
                    << "!\n";

            cout << flush;
            this_thread::sleep_for(chrono::milliseconds(1500));
            spawnEnemy(
                encounter.front()->name
            );

            cout << "\n";
            waitForEnter();
        } else{
            cout << "DOM HAS ARRIVED WITH "
                    << "DARWIN AND GUMBALL!\n"
                    << "You must defeat all three "
                    << "to win.\n\n";

            spawnEnemy("dom");

            cout << "\n\n"
                    << "Dom, Darwin, and Gumball "
                    << "are ready to fight!\n";

            waitForEnter();
        }

        if(!fight(player, encounter, enemyAttackGraphs, totalScore)){
            cout << "You lost :(\n";
            //cout << "\nPress Enter to exit...";
//
            //cin.ignore(10000, '\n');
            //cin.get();

            break;
        }

        string defeated =
                encounter.front()->name;

        encounterQueue.pop();

        if(!encounterQueue.empty()){
            vector<Entity *> nextEncounter =
                    encounterQueue.front();

            string next;

            if(nextEncounter.size() == 1){
                next =
                        nextEncounter.front()->name;
            } else{
                next =
                        "the final boss battle";
            }

            transitionTo(
                defeated,
                next
            );
        } else{
            cout << "You defeated Dom, "
                    << "Darwin, and Gumball! "
                    << "YOU WON!\n";
        }
    }

    this_thread::sleep_for(chrono::milliseconds(1500));
    cout << "\033[2J\033[3J\033[1;1H";
    board.insert(totalScore, player.name);
    board.save();
    board.displayLeaderboard();

    cout << "\nPress Enter to exit...\n";

    cin.ignore(10000, '\n');
    cin.get();

    return 0;
}
