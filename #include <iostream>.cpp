#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <memory>

using namespace std;

// Enum for different room types
// Add fountain of health room, add loot table which includes gold, armor which provides 5 temporary hp, a
// soldier's sword which increases the default damage upon pickup from 3 to 7
//  Add a specific amount of gold the user received when they open a chest and find some.  This should vary random;y
// from 75-100 gold in each chest granted it doesn't hold just armor or a soldier's sword.
//  Add a user input along with the choosing of rooms which prompts if the user want to check their loot if and only
// if they have opened a chest and found some loot

enum class RoomType { TREASURE, ENEMY, TRAP, EMPTY, EXIT };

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

// Function to generate random rooms
Room generateRoom() {
    int randomNum = rand() % 5;
    switch (randomNum) {
        case 0: return Room(RoomType::TREASURE);
        case 1: return Room(RoomType::ENEMY, make_unique<Enemy>("Goblin", 8, 5));
        case 2: return Room(RoomType::TRAP);
        case 3: return Room(RoomType::EXIT);
        default: return Room(RoomType::EMPTY);
    }
}

// Function to validate user input
char getValidInput() {
    char choice;
    while (true) {
        cout << "Choose a door (a, b, c, d): ";
        cin >> choice;
        if (choice == 'a' || choice == 'b' || choice == 'c' || choice == 'd') {
            return choice;
        }
        cout << "Invalid input. Please try again." << endl;
    }
}

// Combat function
void combat(unique_ptr<Enemy>& enemy, int& playerHealth) {
    while (playerHealth > 0 && enemy->getHealth() > 0) {
        cout << "Do you want to (a)ttack or (f)lee? ";
        char action;
        cin >> action;

        if (action == 'f' && rand() % 10 < 8) {
            cout << "You successfully fled!" << endl;
            return;
        } else if (action == 'f') {
            cout << "Failed to flee! The enemy attacks!" << endl;
        }

        enemy->takeDamage(3);
        if (!enemy->isDefeated()) {
            enemy->attack();
            playerHealth -= enemy->getAttackPower();
        } else {
            cout << "You defeated the " << enemy->getName() << "!" << endl;
            return;
        }
    }
}

void gameLoop() {
    srand(time(0));
    int playerHealth = 25;
    bool foundExit = false;
    cout << "Welcome to the Dungeon of Trystine! Choose a door to proceed.\n";

    while (!foundExit && playerHealth > 0) {
        cout << "Your current health: " << playerHealth << "\n";
        char choice = getValidInput();
        Room room = generateRoom();

        switch (room.type) {
            case RoomType::TREASURE:
                cout << "You found a chest of gold and loot!" << endl;
                break;
            case RoomType::ENEMY:
                if (room.enemy) {
                    cout << "A " << room.enemy->getName() << " appears! Prepare for battle!" << endl;
                    combat(room.enemy, playerHealth);
                }
                break;
            case RoomType::TRAP:
                cout << "A trap was triggered! You take 5 damage." << endl;
                playerHealth -= 5;
                break;
            case RoomType::EXIT:
                cout << "You found the exit! You escape the dungeon victorious!" << endl;
                foundExit = true;
                break;
            case RoomType::EMPTY:
                cout << "The room is empty. You move forward." << endl;
                break;
        }

        if (playerHealth <= 0) {
            cout << "You have died. Game over!" << endl;
            break;
        }
    }

    cout << "Game over! Would you like to play again? (y/n): ";
    char retry;
    cin >> retry;
    if (retry == 'y') {
        gameLoop();
    }
}

int main() {
    gameLoop();
    return 0;
}


//// You can include any combination of these C++ concepts from Module 2:
////• Inheritance class relationship
////• Component class relationship
////• File input and/or output
//Concepts: Is-A or Has-A class relationship.
// Class relationship is designed well, implemented robustly,
// and used in the main program in a way that makes sense
//
//File I/O is designed well, implemented
//robustly, and used in the main program in a way that makes sense
// Robust comments and documentation, clearly organized

