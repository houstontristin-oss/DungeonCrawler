//
// Created by Tristin Houston on 1/31/25.
//

////  Dungeon Crawler Game
// Uses classes, enumerated types, and operator overloading.
// Look over notes, fix what is described
// Change the whole basic dungeon function to send you in after you choose a door, only letting you
// escape if you find an exit room instead of giving the player the option to escape every turn


// For some reason there are random door selections which dont select from any of the users, results in zero prompt
// to the user.  I would understand if they were empty rooms, but sometimes it doesnt display that a room was found
// just the user inputs a letter then it skips to the next door selection.  Weird.
// Plus, the users gold doesn't get tracked from what ive tested.  Whether its from a normal chest full of gold and loot
// or a mystery chest, none of the gold I got was tracked.  And that makes me doubt that the golbins I slayed were tracked
// either, as there is no implemented method to track your hunter's certification progress.
// So please in essence, double check what I just said above.  Make sure to iron out the fact that every time the user
// selects a door that they are entering one of the random rooms and not just having a skipped turn.
// Make sure that everything is tracked in order to achieve the users' hunter's certification through the
// slaying of 4 goblins in order to grant access to the lower levels of the dungeon.
// Make sure that if the user finds a soldier's sword, they will keep it in their next run until the user terminates
// the running of the program.
#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <memory>
#include <fstream>

using namespace std;

// Enum for different room types
enum class RoomType { TREASURE, ENEMY, TRAP, EMPTY, EXIT, FOUNTAIN, MYSTERY_CHEST };

// Enemy class
class Enemy {
private:
    string name;
    int health;
    int attackPower;

public:
    Enemy(string n, int h, int a) : name(n), health(h), attackPower(a) {}

    string getName() { return name; }
    int getHealth() { return health; }
    int getAttackPower() { return attackPower; }

    void attack() {
        cout << "The " << name << " attacks you for " << attackPower << " damage!" << endl;
    }

    void takeDamage(int damage) {
        health -= damage;
        cout << "You hit the " << name << " for " << damage << " damage!" << endl;
    }

    bool isDefeated() { return health <= 0; }
};

// Room class
class Room {
public:
    RoomType type;
    unique_ptr<Enemy> enemy;

    Room(RoomType t, unique_ptr<Enemy> e = nullptr) : type(t), enemy(move(e)) {}
};

// Player Stats
struct Player {
    int health = 25;
    int gold = 0;
    bool hasArmor = false;
    bool hasSword = false;
    int attackPower = 3;
    int goblinsSlain = 0;
    int dungeonLevel = 1;
    int roomsExplored = 0;
    bool foundExit = false;
};

// Function to generate random loot
void generateLoot(Player &player) {
    int lootRoll = rand() % 3;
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

// Function to generate random rooms
Room generateRoom(Player &player) {
    if (player.roomsExplored < 10) {
        int randomNum = rand() % 7;
        switch (randomNum) {
            case 0: return Room(RoomType::TREASURE);
            case 1: return Room(RoomType::ENEMY, make_unique<Enemy>("Goblin", 8 + player.dungeonLevel * 2, 5 + player.dungeonLevel));
            case 2: return Room(RoomType::TRAP);
            case 3: return Room(RoomType::FOUNTAIN);
            case 5: return Room(RoomType::MYSTERY_CHEST);
            default: return Room(RoomType::EMPTY);
        }
    } else {
        return Room(RoomType::EXIT);
    }
}

// Combat function
void combat(unique_ptr<Enemy>& enemy, Player &player) {
    while (player.health > 0 && enemy->getHealth() > 0) {
        cout << "Do you want to (a)ttack or (f)lee? ";
        char action;
        cin >> action;

        if (action == 'f' && rand() % 10 < 8) {
            cout << "You successfully fled!" << endl;
            return;
        } else if (action == 'f') {
            cout << "Failed to flee! The enemy attacks!" << endl;
        }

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

// Main game loop
void gameLoop() {
    srand(time(0));
    Player player;

    cout << "Welcome to the Dungeon of Trystine! Choose a door to proceed.\n";

    while (player.health > 0) {
        player.roomsExplored++;
        cout << "Your current health: " << player.health << " | Gold: " << player.gold << " | Dungeon Level: " << player.dungeonLevel << "\n";
        cout << "Choose a door (a, b, c, d): ";
        char choice;
        cin >> choice;

        Room room = generateRoom(player);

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

            case RoomType::FOUNTAIN:
                if (player.health < 25) {
                    cout << "You found the Fountain of Health! Your health is restored." << endl;
                    player.health = 25;
                }
                break;

            case RoomType::MYSTERY_CHEST:
                cout << "A strange chest appears. Will you open it? (y/n): ";
                char chestChoice;
                cin >> chestChoice;

                if (chestChoice == 'y' || chestChoice == 'Y') {
                    generateLoot(player);
                } else {
                    cout << "You decide to leave the chest alone and move forward.\n";
                }
                break;

            case RoomType::EXIT:
                cout << "You found the exit! Escaping the dungeon..." << endl;
                return;

            case RoomType::EMPTY:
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



