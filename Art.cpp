#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;

void printArt(
    const vector<pair<int, char>>& art,
    int width
){
    for(int i = 0; i < static_cast<int>(art.size()); i++){
        cout << art[i].second;

        if((i + 1) % width == 0){
            cout << "\n";
        }
    }

    cout << flush;
}

void selectionSort(
    vector<pair<int, char>>& art,
    int
){
    sort(
        art.begin(),
        art.end(),
        [](const pair<int, char>& a,
           const pair<int, char>& b){
            return a.first < b.first;
        }
    );
}

void readArt(
    string enemy,
    vector<pair<int, char>>& art,
    int& width
){
    ifstream file("art.txt");

    string header = "[e:" + enemy + "]";
    string line;
    bool reading = false;

    while(getline(file, line)){
        if(line == header){
            reading = true;
            continue;
        }

        if(reading){
            if(line.find("[e:") == 0){
                break;
            }

            if(width == 0){
                width = static_cast<int>(line.size());
            }

            for(char c : line){
                art.push_back({
                    static_cast<int>(art.size()),
                    c
                });
            }
        }
    }
}

void spawnEnemy(string enemy){
    vector<pair<int, char>> art;
    int width = 0;

    readArt(enemy, art, width);

    if(art.empty() || width == 0){
        return;
    }

    shuffle(
        art.begin(),
        art.end(),
        mt19937(random_device{}())
    );

    cout << "\033[2J\033[H";

    selectionSort(art, width);
    printArt(art, width);
}
