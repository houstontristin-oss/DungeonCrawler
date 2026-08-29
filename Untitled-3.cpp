


// Please make sure The program utilizes features that incorporate strengths of the languages.  Additionally,
// we need for an impressive amount of information is passed between languages in ways that make sense.
// Make robust comments and documentation, clearly organize

// Im sure there is a cause for my game randomly giving me empty rooms without displaying any text.  Maybe,
// its the fact that there's still a RoomType of Empty, and maybe they're still being generated, just without any prompt
// when they appear automatically triggering the next "Choose a door" prompt

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <memory>
#include <fstream>
#include <json/json.h>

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
        int randomNum = rand() % 7;  // Generates values 0-6
        switch (randomNum) {
            case 0: return Room(RoomType::TREASURE);
            case 1: return Room(RoomType::ENEMY, make_unique<Enemy>("Goblin", 8 + player.dungeonLevel * 2, 5 + player.dungeonLevel));
            case 2: return Room(RoomType::TRAP);
            case 3: return Room(RoomType::FOUNTAIN);
            case 4: return Room(RoomType::MYSTERY_CHEST);
            default: return Room(RoomType::EMPTY);
        }
    } else {
        return Room(RoomType::EXIT);
    }
}

// Combat function
void combat(unique_ptr<Enemy>& enemy, Player &player) {
    while (player.health > 0 && enemy->getHealth() > 0) {
        cout << "Do you want to (a)ttack or (f)lee? \n";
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
            return;
        }
    }
}

void saveRunStats(const Player& player) {
    // Prepare the command to call the Python script
    std::string command = "python3 track_stats.py " + std::to_string(player.gold) + " " + std::to_string(player.dungeonLevel);

    // Call the Python script with the player's stats as arguments
    int result = system(command.c_str());

    // Check if the Python script executed successfully
    if (result != 0) {
        std::cerr << "Error: Python script did not execute successfully!" << std::endl;
    } else {
        std::cout << "Player stats saved successfully." << std::endl;
    }
}


// Main game loop
bool gameLoop() {
    srand(time(0));
    Player player;
    int foesSlainThisFloor = 0;

    std::cout << "\nWelcome to the Dungeon of Trystine! Choose a door to proceed.\n";

    while (player.health > 0) {
        player.roomsExplored++;
        std::cout << "\nDungeon Level: " << player.dungeonLevel
                  << " | Health: " << player.health
                  << " | Gold: " << player.gold
                  << " | Foes Defeated This Floor: " << foesSlainThisFloor << "/5\n";

        std::cout << "Choose a door (a, b, c, d): \n";
        char choice;
        std::cin >> choice;

        Room room = generateRoom(player);

        switch (room.type) {
            case RoomType::TREASURE:
                std::cout << "You found a chest of gold and loot!" << std::endl;
                generateLoot(player);
                break;
            case RoomType::ENEMY:
                if (room.enemy) {
                    std::cout << "A " << room.enemy->getName() << " appears! Prepare for battle!" << std::endl;
                    combat(room.enemy, player);
                    if (room.enemy->isDefeated()) {
                        foesSlainThisFloor++;
                        int goldDropped = 5 + (rand() % 16);
                        player.gold += goldDropped;
                        std::cout << "The goblin dropped " << goldDropped << " gold!\n";
                        if (foesSlainThisFloor >= 5) {
                            player.dungeonLevel++;
                            foesSlainThisFloor = 0;
                            std::cout << "You've cleared this floor! Descending deeper...\n";
                        }
                    }
                }
                break;
            case RoomType::TRAP:
                std::cout << "A trap was triggered! You take 5 damage." << std::endl;
                player.health -= 5;
                break;
            case RoomType::FOUNTAIN:
                if (player.health < 25) {
                    std::cout << "You found the Fountain of Health! Your health is restored." << std::endl;
                    player.health = 25;
                }
                break;
                // add 15% chance of a mimic appearing instead of any kind of loot in the strange chests.
                // 70% chance of just gold from (100-175)
                // 7.5% chance of health potion (instant +10 hp)
                // 7.5% chance of being empty
            case RoomType::MYSTERY_CHEST:
                std::cout << "A strange chest appears. Will you open it? (y/n): \n";
                char chestChoice;
                std::cin >> chestChoice;
                if (chestChoice == 'y' || chestChoice == 'Y') {
                    generateLoot(player);
                } else {
                    std::cout << "You decide to leave the chest alone and move forward.\n";
                }
                break;


                // Additionally, I dont want there to be a randomly found exit anymore.  For this to be a true experience, the player
// should go as far as they can until they die.  No escape.
            case RoomType::EXIT:
                std::cout << "You found the exit! Skidaddling..." << std::endl;
                saveRunStats(player);
                std::cout << "Do you want to restart the game? (y/n): ";
                char restartChoice;
                std::cin >> restartChoice;
                return (restartChoice == 'y' || restartChoice == 'Y');
        }
    }

    std::cout << "Awe, you died! ";
    char restartChoice;
    do {
        std::cout << "Would you like to try again? (y/n): ";
        std::cin >> restartChoice;
        restartChoice = tolower(restartChoice);
    } while (restartChoice != 'y' && restartChoice != 'n');

    if (restartChoice == 'y') {
        system("clear");  // Clears screen
        return true;
    } else {
        return false;
    }
}

int main() {
    bool playAgain = true;
    while (playAgain) {
        playAgain = gameLoop();
    }
    return 0;
}