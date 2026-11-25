# 🏰 Dungeon of Trystine

**Dungeon of Trystine** is a text-based, turn-based dungeon crawler written primarily in **C++**.

## 🎮 Gameplay

The player begins as an adventurer exploring the dungeon with limited health and equipment.

The game uses randomized room generation, meaning each dungeon run can present encounters in a different order.

---

## Room Types

The dungeon contains several different types of rooms:

### Treasure

Treasure rooms reward the player with valuable loot and resources.

### Enemy

Enemy rooms force the player into combat against dangerous creatures.

Players can choose to attack or attempt to flee.

### Trap

Trap rooms may damage the player and create unexpected danger while exploring.

### Empty

Not every room contains danger or treasure. Some rooms are simply empty.

### Fountain

Fountains provide unique interactions while exploring the dungeon.

### Cells

The Cells become available after the player has defeated enough enemies.

Inside, the player may encounter the mysterious **Phantom Solari**, a powerful enemy guarding a valuable reward.

### Stairs

Stairs allow the player to progress deeper into the dungeon when the necessary requirements have been met.

---

## ⚔️ Combat

Combat is turn-based and gives the player a choice between fighting or attempting to escape.

The player's effectiveness in combat can change depending on the equipment they have collected.

Weapons and other upgrades can improve the player's ability to survive stronger encounters.

---

##  Enemies!!!

The dungeon contains hostile enemies that can damage the player and reward them with gold when defeated.

As the player defeats enemies, their progression can unlock additional dungeon content and encounters.

One special enemy is:

### 👻 Phantom Solari

The Phantom Solari is a special enemy encountered within the dungeon's Cells.

Defeating it rewards the player with a significant amount of gold and allows the player to overcome one of the dungeon's more dangerous encounters.

---

##  Player Progression

The player begins with limited resources and must gradually become stronger through exploration.

The game tracks information such as:

*  Health
*  Gold
*  Attack power
*  Equipment
*  Enemies defeated
*  Dungeon level
*   Keys and progression items

Certain encounters and locations become available based on the player's progress.

---

## Statistics and Data Tracking

The main game is written in C++, while a Python script is used to help track player statistics.

Player data is stored using files including:

* `player_stats.json`
* `player_stats.txt`

This allows the game to track information across gameplay sessions and demonstrates communication between multiple programming languages.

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

##  Future Ideas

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


