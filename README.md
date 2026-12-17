ASCIIRPG is a terminal based RPG written in C++20. The player fights several enemies, uses different combat actions, and eventually faces a final battle against Dom, Darwin, and Gumball!!!

Features Include:
- Turn based combat
- Attack, defend, and heal actions
- Randomized enemy encounters
- Weighted enemy attack selection
- ASCII enemy animations
- Score based leaderboard
- Final boss battle
- Multiple data structures implemented in C++

How to run?

If using CMake from the project directory, configure and build the project:
cmake -S . -B build
cmake --build build

Running the game on macOS or Linux:
./build/ASCIIRPG

On Windows, run:
.\build\Debug\ASCIIRPG.exe
*The game should be started from the project directory so it can locate art.txt and leaderboard.txt.

How to Play?
1. Enter a player name.
2. Choose attack, defend, or heal during your turn.
3. If attacking, select an available enemy target.
4. Defeat each encounter to continue.
5. Defeat Dom, Darwin, and Gumball to win.
6. Your score is recorded on the leaderboard after completing the game.

REPO: https://github.com/brpato/ASCIIRPG

to do: 
- more
- implement a more efficient enemy stat lookup
- fix ui
- add bst leaderboard
