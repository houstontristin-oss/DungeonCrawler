# 🏰 Dungeon of Trystine

**Dungeon of Trystine** is a text-based, turn-based dungeon crawler written primarily in **C++**.

The game challenges the player to explore a dangerous dungeon filled with enemies, traps, treasure, mysterious fountains, prison cells, and hidden progression systems. Every room presents a different challenge, and the player must manage their health, gold, equipment, and survival while progressing deeper into the dungeon.

## 🎮 Gameplay

The player begins as an adventurer exploring the dungeon with limited health and equipment.

As the game progresses, the player can:

* ⚔️ Fight enemies
* 🏃 Attempt to flee from combat
* 💰 Collect gold and treasure
* 🪤 Survive dangerous traps
* 🗝️ Purchase and use dungeon keys
* 🧪 Discover different room types
* 👻 Unlock special encounters
* 📈 Track progression and statistics
* 🪜 Advance to new dungeon levels

The game uses randomized room generation, meaning each dungeon run can present encounters in a different order.

---

## 🗺️ Room Types

The dungeon contains several different types of rooms:

### 💰 Treasure

Treasure rooms reward the player with valuable loot and resources.

### ⚔️ Enemy

Enemy rooms force the player into combat against dangerous creatures.

Players can choose to attack or attempt to flee.

### 🪤 Trap

Trap rooms may damage the player and create unexpected danger while exploring.

### ⬛ Empty

Not every room contains danger or treasure. Some rooms are simply empty.

### ⛲ Fountain

Fountains provide unique interactions while exploring the dungeon.

### 🔒 Cells

The Cells become available after the player has defeated enough enemies.

Inside, the player may encounter the mysterious **Phantom Solari**, a powerful enemy guarding a valuable reward.

### 🪜 Stairs

Stairs allow the player to progress deeper into the dungeon when the necessary requirements have been met.

---

## ⚔️ Combat

Combat is turn-based and gives the player a choice between fighting or attempting to escape.

The player's effectiveness in combat can change depending on the equipment they have collected.

Weapons and other upgrades can improve the player's ability to survive stronger encounters.

---

## 👹 Enemies

The dungeon contains hostile enemies that can damage the player and reward them with gold when defeated.

As the player defeats enemies, their progression can unlock additional dungeon content and encounters.

One special enemy is:

### 👻 Phantom Solari

The Phantom Solari is a special enemy encountered within the dungeon's Cells.

Defeating it rewards the player with a significant amount of gold and allows the player to overcome one of the dungeon's more dangerous encounters.

---

## 🧙 Player Progression

The player begins with limited resources and must gradually become stronger through exploration.

The game tracks information such as:

* ❤️ Health
* 💰 Gold
* ⚔️ Attack power
* 🗡️ Equipment
* 👹 Enemies defeated
* 🗺️ Dungeon level
* 🗝️ Keys and progression items

Certain encounters and locations become available based on the player's progress.

---

## 💾 Statistics and Data Tracking

Dungeon of Trystine uses both **C++ and Python**.

The main game is written in C++, while a Python script is used to help track player statistics.

Player data is stored using files including:

* `player_stats.json`
* `player_stats.txt`

This allows the game to track information across gameplay sessions and demonstrates communication between multiple programming languages.

---

## 🛠️ Technologies Used

* **C++** — Core game logic and gameplay systems
* **Python** — Player statistics tracking
* **JSON** — Structured player data storage

---

## 📂 Project Structure

```text
Dungeon-of-Trystine/
│
├── main.cpp
├── track_stats.py
├── player_stats.json
├── player_stats.txt
└── README.md
```

### `main.cpp`

Contains the core game, including:

* Player data
* Dungeon exploration
* Room generation
* Combat
* Enemy encounters
* Loot generation
* Player progression
* Saving game statistics

### `track_stats.py`

A Python script used to update and track player statistics.

### `player_stats.json`

Stores structured player data.

### `player_stats.txt`

Stores saved player statistics in a readable text format.

---

## 🚀 Running the Game

### Requirements

To run Dungeon of Trystine, you will need:

* A C++ compiler with C++17 support
* Python 3

### Compile

```bash
g++ -std=c++17 main.cpp -o dungeon
```

### Run

```bash
./dungeon
```

The game may call the Python statistics script during execution, so make sure Python 3 is installed and the project files remain in the expected locations.

---

## 🎯 What I Learned

Dungeon of Trystine was created as a programming project to explore game development concepts using C++.

Through this project, I practiced and learned more about:

* Object-oriented programming
* Structs and classes
* Random number generation
* Game loops
* Turn-based combat
* Conditional game progression
* File input and output
* JSON-style data handling
* Integrating C++ with Python
* Debugging cross-language projects
* Designing gameplay systems

---

## 🔮 Future Ideas

Possible future improvements include:

* Additional enemy types
* More weapons and equipment
* New dungeon areas
* More complex boss encounters
* Improved save/load systems
* Additional player abilities
* More randomized events
* Expanded story and lore
* Improved JSON parsing
* A graphical version of the game

---

## 👨‍💻 Developer

**Tristin Houston**

Computer Science and Information Systems student with an interest in software development, game development, and building interactive systems.

---

*Dungeon of Trystine is a personal C++ programming project created to explore game development, procedural systems, player progression, and multi-language software integration.*
