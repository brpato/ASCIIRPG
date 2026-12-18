Group Members: 
- Debora Velazquez
- Bryan Huynh

ASCIIRPG is a terminal based RPG written in C++20. The player fights several enemies, uses different combat actions, and eventually faces a final battle against Dom, Darwin, and Gumball!!!

How to Play?
1. Enter a player name.
2. Choose attack, defend, or heal during your turn.
3. If attacking, select an available enemy target.
4. Defeat each encounter to continue.
5. Defeat Dom, Darwin, and Gumball to win.
6. Your score is recorded on the leaderboard after completing the game.

How to run?
- If using CMake from the project directory, configure and build the project:
  cmake -S . -B build
  cmake --build build

- Running the game on macOS or Linux:
  ./build/ASCIIRPG

- On Windows, run:
  .\build\Debug\ASCIIRPG.exe
  *The game should be started from the project directory so it can locate art.txt and leaderboard.txt.

- downloading the zip in releases might also work

Features Include:
- Turn based combat
- Attack, defend, and heal actions
- Randomized enemy encounters
- Weighted enemy attack selection
- ASCII enemy animations
- Score based leaderboard
- Final boss battle
- Multiple data structures implemented in C++

Data Structures Implemented
- Entity structure: Stores the player or an enemy's name, maximum health, current health, attack power, and defending status. It also provides attack, defend, and heal functions.

- Vector: Stores enemies in an encounter, selected enemies, available actions, ASCII-art characters, and leaderboard results. Vectors allow these collections to grow dynamically.

- Queue: EnemyQueue stores encounters in First in Last out order. The first encounter added is the first encounter played, and each encounter is removed after it is defeated.

- Circular linked list: inkedList creates the battle order. The list contains the player and enemies, and its last node points back to the first node so turns can continue in a cycle.

- Unordered map: unordered_map stores enemy information and attack graphs by name, allowing the game to quickly find an enemy's combat behavior.

- Weighted attack graph: AttackGraph stores possible enemy attacks and their probability weights. A random roll selects an attack, while some attacks require the enemy to charge before executing them.

- Binary search tree: The leaderboard uses a BST. Each node stores a score, player name, and left and right child pointers. Reverse in order traversal displays the highest scores first. The tree keeps a maximum of ten entries and saves them to leaderboard.txt.

- Selection sort: The ASCII art is shuffled and then organized with selection sort, creating the animation effect of the enemy image being assembled in the terminal.


REPO: https://github.com/brpato/ASCIIRPG

to do: 
- more
- implement a more efficient enemy stat lookup
- fix ui
- add bst leaderboard
