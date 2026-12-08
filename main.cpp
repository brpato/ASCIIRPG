#include <iostream>

using namespace std;

struct Entity{
    string name;
    int hp;
    int atk;

    void attack(Entity& target){
        target.hp -= atk;
        cout << target.name << " took " << atk << " dmg!\n";
    }
};

struct Node{
    Entity* entity;
    Node* next;
};

class LinkedList{
private:
    Node* head = nullptr;
public:
    ~LinkedList(){
        if(head == nullptr) return;
        Node* current = head->next;
        while(current != head){
            Node* next = current->next;
            delete current;
            current = next;
        }
        delete head;
    }

    void insertEnd(Entity* x){
        Node* newNode = new Node{x};
        if(head == nullptr){
            head = newNode;
            newNode->next = head;
            return;
        }

        Node* current = head;
        while(current->next != head) current = current->next;
        current->next = newNode;
        newNode->next = head;
    }

    Node* getHead(){
        return head;
    }
};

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