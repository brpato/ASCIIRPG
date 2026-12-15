#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>
#include <thread>
#include <chrono>

using namespace std;

void printArt(const vector<pair<int, char>>& art, int width){
    for(int i = 0; i < art.size(); i++){
        cout << art[i].second;
        if((i + 1) % width == 0) cout << "\n";
    }
    cout << flush;
}

void selectionSort(vector<pair<int, char>>& art, int width){
    int height = static_cast<int>(art.size()) / width;
    for(int i = 0; i < static_cast<int>(art.size()) - 1; i++){
        int smalli = i;
        for(int j = i + 1; j < static_cast<int>(art.size()); j++){
            if(art[j].first < art[smalli].first) smalli = j;
        }
        if(smalli != i){
            swap(art[i], art[smalli]);
            if(i % 25 == 0){ //make the number bigger for faster unscramble
                cout << "\033[" << height << "A\r";
                printArt(art, width);
                //this_thread::sleep_for(chrono::milliseconds(25));
            }
        }
    }
    cout << "\033[" << height << "A\r";
    printArt(art, width);
}

void readArt(string enemy, vector<pair<int, char>>& art, int& width){
    ifstream file("art.txt");
    string header = "[e:" + enemy + "]", line;
    bool reading = false;
    while(getline(file, line)){
        if(line == header){
            reading = true;
            continue;
        }
        if(reading){
            if(line.find("[e:") == 0) break;
            if(width == 0) width = static_cast<int>(line.size());
            for(char c : line) art.push_back({art.size(), c});
        }
    }
}

void spawnEnemy(string enemy){
    vector<pair<int, char>> art;
    int width = 0;
    readArt(enemy, art, width);
    if(art.empty() || width == 0) return;
    shuffle(art.begin(), art.end(), mt19937(random_device{}()));
    cout << "\033[2J\033[H";
    printArt(art, width);
    selectionSort(art, width);
}