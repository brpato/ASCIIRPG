#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <utility>
#include <vector>

using namespace std;

void printArt(const vector<pair<int, char>>& art, int width) {
    if (width <= 0) return;

    for (size_t i = 0; i < art.size(); ++i) {
        cout << art[i].second;

        if ((i + 1) % static_cast<size_t>(width) == 0) {
            cout << '\n';
        }
    }

    if (art.size() % static_cast<size_t>(width) != 0) {
        cout << '\n';
    }

    cout << flush;
}

void selectionSort(vector<pair<int, char>>& art, int width) {
    for (size_t i = 0; i + 1 < art.size(); ++i) {
        size_t smallest = i;

        for (size_t j = i + 1; j < art.size(); ++j) {
            if (art[j].first < art[smallest].first) {
                smallest = j;
            }
        }

        if (smallest != i) {
            swap(art[i], art[smallest]);
        }

        // Redraw periodically so the sorting animation stays readable.
        if (i % 50 == 0) {
            cout << "\033[2J\033[H";
            printArt(art, width);
            this_thread::sleep_for(chrono::milliseconds(25));
        }
    }

    // Show the finished image.
    cout << "\033[2J\033[H";
    printArt(art, width);
}

void readArt(
    const string& enemy,
    vector<pair<int, char>>& art,
    int& width
) {
    ifstream file("art.txt");

    if (!file) {
        cerr << "Could not open art.txt\n";
        return;
    }

    const string header = "[e:" + enemy + "]";
    string line;
    bool reading = false;

    while (getline(file, line)) {
        if (line == header) {
            reading = true;
            continue;
        }

        if (reading) {
            if (line.rfind("[e:", 0) == 0) {
                break;
            }

            if (width == 0) {
                width = static_cast<int>(line.size());
            } else if (static_cast<int>(line.size()) != width) {
                cerr << "Artwork for " << enemy
                     << " has rows with different widths.\n";
                art.clear();
                width = 0;
                return;
            }

            for (char character : line) {
                art.push_back({
                    static_cast<int>(art.size()),
                    character
                });
            }
        }
    }

    if (!reading) {
        cerr << "No artwork found for enemy: " << enemy << '\n';
    }
}

void spawnEnemy(string enemy) {
    vector<pair<int, char>> art;
    int width = 0;

    readArt(enemy, art, width);

    if (art.empty() || width == 0) {
        return;
    }

    shuffle(art.begin(), art.end(), mt19937(random_device{}()));

    cout << "\033[2J\033[H";
    printArt(art, width);
    selectionSort(art, width);
}
