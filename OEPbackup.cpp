/*
    Dungeon Crawler Game
    Developed by Tristin Houston on 1/31/25

    This game is a turn-based dungeon crawler that utilizes C++ features such as:
    - Classes and Object-Oriented Programming (OOP)
    - Enumerated Types
    - Operator Overloading
    - File Input/Output
    - Randomized Room Generation

    Features:
    - Player explores a dungeon room by room.
    - Encounters different room types: treasure, enemies, traps, fountains, and exits.
    - Engages in combat with enemies, gaining experience and gold.
    - Can only escape if an exit room is found.
*/

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <memory>
#include <fstream>

using namespace std;

// Enum for different room types in the dungeon
enum class RoomType { TREASURE, ENEMY, TRAP, EMPTY, EXIT, FOUNTAIN };

// Enemy class representing different monsters encountered in the dungeon
class Enemy {
private:
    string name;  // Name of the enemy
    int health;   // Health points of the enemy
    int attackPower;  // Attack strength of the enemy

public:
    // Constructor to initialize enemy properties
    Enemy(string n, int h, int a) : name(n), health(h), attackPower(a) {}

    // Getter methods to retrieve enemy attributes
    string getName() { return name; }
    int getHealth() { return health; }
    int getAttackPower() { return attackPower; }

    // Enemy performs an attack on the player
    void attack() {
        cout << "The " << name << " attacks you for " << attackPower << " damage!" << endl;
    }

    // Reduce enemy health when attacked
    void takeDamage(int damage) {
        health -= damage;
        cout << "You hit the " << name << " for " << damage << " damage!" << endl;
    }

    // Check if the enemy has been defeated
    bool isDefeated() { return health <= 0; }
};

// Room class representing a dungeon room
class Room {
public:
    RoomType type;  // Type of the room
    unique_ptr<Enemy> enemy;  // Pointer to an enemy (if applicable)

    // Constructor for creating a room, optionally with an enemy
    Room(RoomType t, unique_ptr<Enemy> e = nullptr) : type(t), enemy(move(e)) {}
};

// Player structure representing the player's stats and attributes
struct Player {
    int health = 25;  // Initial health points
    int gold = 0;  // Amount of gold collected
    bool hasArmor = false;  // Flag indicating if armor is obtained
    bool hasSword = false;  // Flag indicating if sword is obtained
    int attackPower = 3;  // Base attack power
    int goblinsSlain = 0;  // Counter for goblins defeated
    int dungeonLevel = 1;  // Tracks the dungeon depth
};

// Function to generate random loot when a player finds a treasure room
void generateLoot(Player &player) {
    int lootRoll = rand() % 3;  // Randomize loot type
    if (lootRoll == 0) {
        int goldAmount = 75 + (rand() % 26);
        player.gold += goldAmount;
        cout << "You found " << goldAmount << " gold!" << endl;
    } else if (lootRoll == 1 && !player.hasArmor) {
        player.hasArmor = true;
        cout << "You found armor! (+5 temporary HP)" << endl;
    } else if (lootRoll == 2 && !player.hasSword) {
        player.hasSword = true;
        player.attackPower = 7;
        cout << "You found a soldier's sword! (Attack increases from 3 to 7)" << endl;
    } else {
        cout << "The chest was empty..." << endl;
    }
}

// Function to generate a random room based on dungeon level
Room generateRoom(int dungeonLevel) {
    int randomNum = rand() % 6;
    switch (randomNum) {
        case 0: return Room(RoomType::TREASURE);
        case 1: return Room(RoomType::ENEMY, make_unique<Enemy>("Goblin", 8 + dungeonLevel * 2, 5 + dungeonLevel));
        case 2: return Room(RoomType::TRAP);
        case 3: return Room(RoomType::EXIT);
        case 4: return Room(RoomType::FOUNTAIN);
        default: return Room(RoomType::EMPTY);
    }
}

// Combat function where the player battles an enemy
void combat(unique_ptr<Enemy>& enemy, Player &player) {
    while (player.health > 0 && enemy->getHealth() > 0) {
        cout << "Do you want to (a)ttack or (f)lee? ";
        char action;
        cin >> action;

        // Player attempts to flee with an 80% success rate
        if (action == 'f' && rand() % 10 < 8) {
            cout << "You successfully fled!" << endl;
            return;
        } else if (action == 'f') {
            cout << "Failed to flee! The enemy attacks!" << endl;
        }

        // Player attacks enemy
        enemy->takeDamage(player.attackPower);
        if (!enemy->isDefeated()) {
            enemy->attack();
            player.health -= enemy->getAttackPower();
        } else {
            cout << "You defeated the " << enemy->getName() << "!" << endl;
            player.goblinsSlain++;
            return;
        }
    }
}

// Function to track and save player stats to a file
void saveStats(Player &player) {
    ofstream file("player_stats.txt", ios::app);
    file << "Gold collected: " << player.gold << ", Goblins slain: " << player.goblinsSlain 
         << ", Dungeon Level: " << player.dungeonLevel << endl;
    file.close();
}

// Main game loop handling the dungeon exploration
void gameLoop() {
    srand(time(0)); // Seed random generator
    Player player;

    cout << "Welcome to the Dungeon of Trystine! Choose a door to proceed.\n";

    while (player.health > 0) {
        cout << "Your current health: " << player.health << " | Gold: " << player.gold 
             << " | Dungeon Level: " << player.dungeonLevel << "\n";
        cout << "Choose a door (a, b, c, d): ";
        char choice;
        cin >> choice;

        Room room = generateRoom(player.dungeonLevel);
        switch (room.type) {
            case RoomType::TREASURE:
                cout << "You found a chest of gold and loot!" << endl;
                generateLoot(player);
                break;
            case RoomType::ENEMY:
                if (room.enemy) {
                    cout << "A " << room.enemy->getName() << " appears! Prepare for battle!" << endl;
                    combat(room.enemy, player);
                }
                break;
            case RoomType::TRAP:
                cout << "A trap was triggered! You take 5 damage." << endl;
                player.health -= 5;
                break;
            case RoomType::EXIT:
                cout << "You found the exit!" << endl;
                break;
            case RoomType::FOUNTAIN:
                cout << "You found the Fountain of Health! Your health is restored to full." << endl;
                player.health = 25;
                break;
            default:
                cout << "The room is empty. You move forward." << endl;
                break;
        }
    }
    cout << "You have died. Game over!" << endl;
}

int main() {
    gameLoop();
    return 0;
}
