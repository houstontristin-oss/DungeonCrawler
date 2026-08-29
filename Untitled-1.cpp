//
// Created by Tristin Houston on 1/31/25.
//

////  Dungeon Crawler Game
// Uses classes, enumerated types, and operator overloading.
// Look over notes, fix what is described
// Change the whole basic dungeon function to send you in after you choose a door, only letting you
// escape if you find an exit room instead of giving the player the option to escape every turn


#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <memory>  // smart pointers


using namespace std;

// Enum for different room types
enum class RoomType { TREASURE, ENEMY, TRAP, EMPTY };

// Enemy class
//Memory Leak Risk: The dynamically allocated Enemy*
// in Room is not consistently deleted, leading to potential memory leaks. Fix
class Enemy {
private:
    string name;
    int health;
    int attackPower;

public:
    Enemy(string n, int h, int a) : name(n), health(h), attackPower(a) {}

    string getName() { return name; }
// Contains getName method for the Enemy class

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


    void attack() {
        cout << "The " << name << " attacks you for " << attackPower << " damage!" << endl;
    }

    bool isDefeated() { return health <= 0; }

    void takeDamage(int damage) {
        health -= damage;
        cout << "You hit the " << name << " for " << damage << " damage!" << endl;
    }

    int getAttackPower() { return attackPower; }
    int getHealth() { return health; }
};

// Room class
class Room {
public:
    RoomType type;
    unique_ptr<Enemy> enemy, Goblin;  // Use smart pointer

    Room(RoomType t, Enemy* e = nullptr) : type(t), enemy(e) {}

    // Destructor not needed since unique_ptr automatically deletes enemy
};


// Function to generate random rooms
Room generateRoom() {
    int randomNum = rand() % 4;
    switch (randomNum) {
        case 0: return Room(RoomType::TREASURE);
        case 1: return Room(RoomType::ENEMY, make_unique<Enemy>("Goblin", 8, 5).release());
        case 2: return Room(RoomType::TRAP);
        default: return Room(RoomType::EMPTY);
    }
}


// Function to validate user input
char getValidInput() {
    char choice;
    while (true) {
        // Sometimes when selecting a door, it doesnt display what kind of room you enter
        // and just displays the players hp, need to fix that, make sure each room is labeled upon
        // entry.  And if there is a chance for some reason that the user is able to enter an empty room
        // then either describe that its an empty room or just make the other rooms which contain chests with
        // armor or loot, an enemy, an escape, or a trap to have a higher chance of appearing than an empty room.
        cout << "Choose a door (a, b, c, d): ";
        cin >> choice;
        if (choice == 'a' || choice == 'b' || choice == 'c' || choice == 'd') {
            return choice;
        }
        cout << "Invalid input. Please try again." << endl;
    }
}

int main() {
    srand(time(0));
    int playerHealth = 25;
    cout << "Welcome to the Dungeon of Trystine! Choose a door to proceed.\n";

    while (true) {
        cout << "Your current health: " << playerHealth << "\n";
        char choice = getValidInput();
        Room room = generateRoom();

        switch (room.type) {
            case RoomType::TREASURE:
                // Need to add a tally of all the loot the user has collected.  Make some chests
                // contain armor which gives 5 temporary health for each plate. Need to make an option
                // above the option to leave the dungeon which prompts the user of whehter or not
                // they would like to see their loot total.
                cout << "You found a chest of gold and loot!" << endl;
                break;

        //   Why is all of this code greyed out
        // maybe its time to separate this project into subfiles which call upon each other
        // in order to increase simplicity and flow of the project.  And to also
        // stop getting this greyed out code.  Since the enemy generator doesnt even function when debugging at the moment


                if (room.enemy) {
                    cout << "A " << room.enemy->getName() << " appears! Prepare for battle!" << endl;
                } else {
                    cout << "ERROR: Enemy room generated without an enemy!" << endl;
                }
                while (playerHealth > 0 && room.enemy->getHealth() > 0) {
                    cout << "Do you want to (a)ttack or (f)lee? ";
                    char action;
                    cin >> action;
                    if (action == 'f') {
                        // Fleeing Mechanic Not Yet Implemented: The player doesn’t currently
                        // have the 80% escape chance; goblins must be fought to proceed. Add
                        if (rand() % 10 < 8) {  // 80% success rate
                            cout << "You successfully fled the battle!" << endl;
                            room.enemy.reset();  // Smart pointer deletes enemy
                            break;
                        } else {
                            cout << "You failed to flee! The Goblin attacks!" << endl;
                        }

                        // Combat Continuation Issue: After encountering an enemy, the game doesn’t handle
                    // turn-based combat properly—it prints the attack message but doesn’t allow the player to fight back.
                    // Add a combat function to handle the ability for the user to attack back.
                        room.enemy->takeDamage(3);
                    if (!room.enemy->isDefeated()) {
                        room.enemy->attack();
                        playerHealth -= room.enemy->getAttackPower();
                    } else {
                        cout << "You defeated the Goblin!" << endl;
                        break;
                    }
                        if (playerHealth <= 0) {
                            //  Add a prompt after game over screen to ask the user if they'd like to try again
                            cout << "You have perished and dropped all of your belongings... Game over." << endl;
                            return 0;  // End game
                        }
                }
                break;
            }
                // End of greyed out code
            case RoomType::TRAP:
                cout << "A trap was triggered! You take 5 damage." << endl;
                playerHealth -= 5;
                break;
            case RoomType::EMPTY:
                cout << "The room is empty. You move forward." << endl;
                break;
            case RoomType::ENEMY:
                break;
        }
        // Need to validate when asking y/n to leave dungeon.  Game ends if user inputs another letter
        // which I do not want.  Require y or n and validate input.  Even though Im aiming to change the option
        // of escape to a room which the user has a chance of stumbling upon, it should still ask the user y/n
        // and if they say n then they are locked into the dungeon until they randomly stumble upon another
        // escape room
        cout << "Your current health: " << playerHealth << "\n";
        if (playerHealth <= 0) {
            cout << "You have died. Game over!" << endl;
            break;
        }
        cout << "Do you want to continue exploring? (y/n): ";
        char cont;
        cin >> cont;
        if (cont != 'y') break;
    }

    cout << "Game over!" << endl;
    return 0;
}

// You can include any combination of these C++ concepts from Module 2:
//• Inheritance class relationship
//• Component class relationship
//• File input and/or output
// All of the concepts that you use in your main program must be clearly listed in your README.md file
//Main program uses many concepts from Module 2; interactive with all
//user input validated correctly; sufficiently complex for an open-ended project
//Robust testing program that is organized into functions and has
//multiple test cases for each nontrivial class method

//Concepts: Is-A or Has-A class relationship.
// Class relationship is designed well, implemented robustly,
// and used in the main program in a way that makes sense
//
//File I/O is designed well, implemented
//robustly, and used in the main program in a way that makes sense
// Robust comments and documentation, clearly organized

