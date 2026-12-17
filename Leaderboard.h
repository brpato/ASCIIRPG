//
// Created by bryan on 12/16/2026.
//

#ifndef ASCIIRPG_LEADERBOARD_H
#define ASCIIRPG_LEADERBOARD_H

#include <vector>
#include <string>
#include <fstream>

struct LBSpot{
    int value;
    std::string name;
    LBSpot* left = nullptr;
    LBSpot* right = nullptr;
};

class BST{
private:
    LBSpot* root = nullptr;
    int count = 0;

    static void clear(const LBSpot* current){
        if(!current) return;
        clear(current->left);
        clear(current->right);
        delete current;
    }

    static void reverseInOrderT(const LBSpot* current, std::vector<std::pair<int, std::string>> &result){
        if(!current) return;
        reverseInOrderT(current->right, result);
        result.push_back({current->value, current->name});
        reverseInOrderT(current->left, result);
    }
public:
    ~BST(){ clear(root); }

    void insert(const int val, const std::string& name){
        if(!root){
            root = new LBSpot{val, name};
        }
        else{
            LBSpot* current = root;
            while(true){
                if(current->value > val){
                    if(current->left == nullptr){
                        current->left = new LBSpot{val, name};
                        break;
                    }
                    current = current->left;
                } else{
                    if(current->right == nullptr){
                        current->right = new LBSpot{val, name};
                        break;
                    }
                    current = current->right;
                }
            }
        }
        count++;
        if(count > 10) removeMin();
    }

    void removeMin(){
        if(!root) return;
        LBSpot* current = root;
        if(!current->left){
            root = root->right;
            delete current;
            count--;
            return;
        }
        LBSpot* parent = nullptr;
        while(current->left){
            parent = current;
            current = current->left;
        }
        parent->left = current->right;
        delete current;
        count--;
    }

    std::vector<std::pair<int, std::string>> reverseInOrderT() const{
        std::vector<std::pair<int, std::string>> result;
        reverseInOrderT(root, result);
        return result;
    }

    void save(){
        std::ofstream file("leaderboard.txt");
        auto result = reverseInOrderT();
        for(auto i : result) file << i.first << " " << i.second << '\n';
    }

    void load(){
        std::ifstream file("leaderboard.txt");
        std::string name;
        int score;
        while(file >> score >> name) insert(score, name);
    }

    void displayLeaderboard(){
        std::cout << "=== leaderboard ===\n";
        auto result = reverseInOrderT();
        for(int i = 0; i < 10; i++){
            std::cout << (i + 1) << ". ";
            if(i < result.size()) std::cout << result[i].second << "      " << result[i].first << '\n';
            else std::cout << "---\n";
        }
    }
};

#endif //ASCIIRPG_LEADERBOARD_H
