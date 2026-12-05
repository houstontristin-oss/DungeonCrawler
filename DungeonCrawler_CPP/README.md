# M3OEP-thousto2
continuation of M1OEP

Tristin Houston's Open Ended Project

Idea: Dungeon crawler with room selection, validation for user input, medieval-themed elements like enemies and treasure, and options for interaction.

Room Exploration: Players choose between four doors (a, b, c, d), each leading to a random event (treasure, enemy, trap, or empty room).
Combat System: Turn-based fights against enemies like goblins. Players start with fists (3 DMG), goblins have 8 HP and deal 5 DMG.
Flee Mechanic: 80% success rate. If fleeing fails, the goblin attacks.
Health System: Player starts with 25 HP. Damage taken from enemies and traps affects survival.
Treasure System: Randomized loot includes weapons, armor, gold, and potions.
Traps: Players must react to traps that can deal damage or present challenges.
Input Validation: Ensures correct input for room choices (a-d) and exploration (y/n).

Concepts Used: classes, enumerated types, and operator overloading.

Memory Leak Risk: The dynamically allocated Enemy* in Room is not consistently deleted, leading to potential memory leaks.
Null Pointer Dereference: If a room is not an ENEMY type, room.enemy->attack(); will cause a crash when trying to access nullptr.
Combat Continuation Issue: After encountering an enemy, the game doesn’t handle turn-based combat properly—it prints the attack message but doesn’t allow the player to fight back.
Trap Interactions Lack Depth: The trap currently prints a message but doesn’t actively affect player health or offer a reaction option.
- Player Health Not Displayed Consistently: While health is deducted in combat, it is not printed after every action, making it harder to track survival status.
- Fleeing Mechanic Not Yet Implemented: The player doesn’t currently have the 80% escape chance; goblins must be fought to proceed.
- No Game Over Condition: If the player's health reaches 0, the game does not end automatically, allowing continued exploration while "dead."

Striving to implement new rooms creative rooms, a loot tally, different enemy variations, armor to wear...
Change the whole basic dungeon function to send you in after you choose a door, only letting you escape if you find an exit room instead of giving the player the option to escape every turn
Add more enemy types (e.g., skeletons, trolls).
Introduce a shop where gold can be spent on upgrades.
Allow more weapon choices beyond just the sword.
Implement special abilities (e.g., magic spells or shields).


Summary of Features  
|    Feature	               |    Details
Random Dungeon Generation	     Every room is randomly chosen.
Turn-Based Combat	             The player fights enemies, choosing to attack or flee.
Scaling Difficulty	             Enemies get stronger as the dungeon level increases.
Item Collection	                 Player can find gold, armor, and a sword.
Health Recovery	                 Fountains restore full HP.
Traps	                         Instantly damage the player.
Dungeon Progression            	Killing 4 goblins advances to a new level.
Escape Mechanic	               The player can leave via an exit room.
Permanent Death	                 If HP reaches 0, the game ends.
Stat Tracking	                 Gold, kills, and level are saved to a file.


//// Your README.md file should include:
// - Your name(s)
// - Any added installations necessary to run the program
// - A summary of your program
// - Which language your program starts in, and which other language(s) it uses
//- How you use each language in the program and why the language is a good choice for that use
//- How the languages are connected (i.e. which one calls which, and where in your code)
//- Any known bugs at time of submission
//- Future work (how you could expand the program with more time)
//- Citations for any code not written by you or the instructor
//- The grade you think you have earned, based on the grading rubric below, with justification