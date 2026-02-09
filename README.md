
# Xonix: Tactical Territory Expansion

A modern C++ recreation of the classic **Xonix** arcade game. This project emphasizes **modular software architecture**, featuring multi-player modes, dynamic difficulty scaling, and a persistent scoring system.

## ## 🕹️ Game Overview

In Xonix, the player controls a marker that moves across a grid. The goal is to capture territory by drawing trails and connecting them back to "safe" zones. However, if an enemy touches your trail before you complete the shape, or if you collide with an enemy, you lose a life.

### ### Game Modes

* **Single Player**: Navigate levels of increasing difficulty (**Easy, Medium, Hard**).
* **Two-Player (Co-op)**: Two players work together or compete for space. Watch out—crossing the other player's trail will cause a collision!
* **Continuous Mode**: Survival of the fittest. Enemies increase every 30 seconds and speed ramps up every 20 seconds.

## ## 🚀 Key Features

* **Modular Design**: Developed using 5 distinct `.cpp` files for high maintainability and organized logic.
* **Smart Enemy AI**: Features circular and zigzag movement patterns.
* **Power-Up System**: Use the **'P'** key to freeze time, stopping all enemies and opponents for 3 seconds.
* **Persistent Leaderboard**: Automatically saves and sorts the **Top 5** high scores and completion times to `scoreboard.txt`.
* **Dynamic Scoring**: Earn bonus points for capturing large areas (10+ tiles) in a single move.

---

## ## ⌨️ Controls

| Action | Player 1 | Player 2 |
| --- | --- | --- |
| **Move** | Arrow Keys | W, A, S, D |
| **Power-up** | P | P |
| **Menu Select** | Num Keys (1-4) | - |

---

## ## ⚙️ Setup & Installation

### ### 1. Environment Requirements

* **Language**: C++11 or higher.
* **Library**: SFML (Simple FastMedia Library).
* **IDE**: Visual Studio (recommended), Code::Blocks, or VS Code.

### ### 2. Compilation

Because the project is modular, you must compile all `.cpp` files together.

**Option A: Visual Studio**

1. Create an empty C++ Project.
2. Drag and drop all `.cpp` and `.hpp` files into the **Solution Explorer**.
3. Link the SFML dependencies in **Project Properties > Linker > Input**.

**Option B: Command Line (GCC)**

```bash
g++ main.cpp one_player_mode.cpp two_player_mode.cpp one_player_continues_mode.cpp two_player_continues_mode.cpp globals.cpp -o XonixGame -lsfml-graphics -lsfml-window -lsfml-system

```

### ### 3. Assets

Ensure the following files are in the same directory as your executable:

* `arial.ttf` (or your chosen font file).
* Background images for the menu.
* `scoreboard.txt` (The program will create this if it doesn't exist).

---

## ## 📂 Project Structure

* `main.cpp`: Entry point, main menu, and mode switching.
* `one_player_mode.cpp`: Handles logic for Easy/Medium/Hard single-player levels.
* `two_player_mode.cpp`: Manages dual-input and player-to-player collision.
* `continues_mode files`: Logic for infinite scaling difficulty.
* `globals.cpp`: Shared variables (Grid array, Score, Timer).
* `scoreboard.txt`: Data storage for rankings.

---

## ## 🎓 Development Credits

**Project:** Programming Fundamentals Final

**Developer:** [Kanwal Fatima/Ayesha Faryal]

**Semester:** Fall 2025