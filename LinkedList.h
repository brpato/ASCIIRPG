#ifndef ASCIIRPG_LINKEDLIST_H
#define ASCIIRPG_LINKEDLIST_H

#include "Entity.h"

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

#endif