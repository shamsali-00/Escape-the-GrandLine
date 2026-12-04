# 🏴‍☠️ Escape the Grand Line

## About the Game

Escape the Grand Line is a graphical game developed in C++ as our Programming Fundamentals semester project. The game is inspired by the pirate and ocean world of *One Piece*.

The game has two main levels. In the Simple Level, the player explores a maze, collects a key, avoids enemies and tries to reach the exit gate. In the Boss Level, the player faces a boss and has to avoid its attacks while shooting back.

We developed the game using the C++ concepts covered in our course and the custom graphics and console libraries provided for the project.

## Game Levels

### 1. Simple Level

The Simple Level is based on maze navigation. The player has to move through the maze, collect the required key and reach the exit gate while dealing with enemies.

Main features of this level include:

- A maze made using a two-dimensional array.
- Player movement through the maze.
- Key collection and an exit gate.
- Three enemies with individual detection ranges.
- A distance-based enemy chase system.
- A health/lives display.
- An extra-life power-up.
- A temporary enemy-freeze power-up.

The player needs to plan their movement, avoid the enemies and use the available power-ups carefully to complete the level.

### 2. Boss Level

The Boss Level introduces a different type of gameplay. Instead of exploring a maze, the player has to fight against a boss.

Main features include:

- The boss moves vertically in its designated area.
- The boss fires five bullets in a spread pattern.
- The player can move in four directions.
- The player can fire bullets to attack the boss.
- The player and the boss each start with five lives.

The aim is to avoid the boss's attacks and hit the boss until its lives are finished.

## Our Main Feature: Distance-Based Enemy Chase System

One of the most challenging parts of our project was developing the enemy chase system in the Simple Level. We wanted the enemies to react to the player's position instead of moving randomly or all chasing the player at the same time.

We developed a system in which each enemy is checked independently, and the closest eligible enemy is selected as the active chaser.

### How the System Works

**1. Individual Detection Ranges**

Each of the three enemies has its own detection range. When the player enters an enemy's range, that enemy becomes eligible to chase the player.

The detection of one enemy does not stop the other enemies from checking their own ranges.

**2. Distance Calculation**

The game calculates the distance between the player's position and each eligible enemy. These calculations help determine which eligible enemy is closest to the player.

**3. Closest Enemy Selection**

After checking the eligible enemies, the system selects the closest one as the active chaser. The other enemies do not automatically move just because one enemy has become active.

**4. Dynamic Switching**

The system keeps checking the distances while the player moves. For example, if Enemy A is chasing the player and the player moves closer to Enemy B, Enemy B can become the active chaser if it is eligible and closer.

This means the active enemy can change according to the player's movement.

**5. Recorded Player Path**

The chase system uses the player's recorded movement path. The active enemy follows the stored path rather than simply trying to occupy the player's current position. This also helps the enemy trail behind the player.

**6. Separate Enemy Behaviour**

Each enemy has its own position and movement behaviour. This allows the enemies to be checked independently and makes the chase system more organized.

This feature makes the maze more challenging because the player has to pay attention to the positions of all three enemies.

## Health System and Power-Ups

The Simple Level includes a health system that keeps track of the player's remaining lives. The health display is updated when the player's life changes.

The game also includes two power-ups:

- **Extra Life:** Adds an additional life for the player.
- **Enemy Freeze:** Temporarily stops enemy movement, giving the player an opportunity to move through the maze.

These power-ups give the player additional ways to handle difficult situations during the level.

## Programming Concepts Used

We used the programming concepts studied in Programming Fundamentals to build the game, including:

- Variables and data types
- `if-else` statements
- Loops
- User-defined functions
- One-dimensional arrays
- Two-dimensional arrays
- Pointers
- Basic mathematical calculations
- Coordinate-based movement
- Distance calculations
- Collision detection
- Conditions for game logic

## Technologies and Tools

- **Programming Language:** C++
- **IDE:** Visual Studio 2022
- **Platform:** Windows
- **Graphics:** Custom graphics library
- **Console Functions:** Custom console library

### Custom Library Files

- `mygraphics.cpp` and `mygraphics.h` — graphics function implementation and declarations.
- `myconsole.cpp` and `myconsole.h` — console function implementation and declarations.

## Project Files

| File Name | Purpose |
|---|---|
| `Escape the GrandLine.cpp` | Main game source code |
| `mygraphics.cpp` | Graphics function definitions |
| `mygraphics.h` | Graphics function declarations |
| `myconsole.cpp` | Console function definitions |
| `myconsole.h` | Console function declarations |
| `Project rough.slnx` | Visual Studio solution file |
| `Project rough.vcxproj` | Visual Studio project configuration |
| `Project rough.vcxproj.filters` | Visual Studio project file organization |

## How to Run the Game

1. Clone or download this repository.
2. Open the Visual Studio solution file.
3. Make sure the source and header files are included in the project.
4. Build the project in Visual Studio.
5. Run the application.

## What We Learned

While working on this project, we got practical experience in using C++ concepts to develop a graphical game. We learned how to divide a large program into functions, work with arrays, manage player and enemy positions, and use conditions to control gameplay.

The enemy chase system was one of the most challenging parts because it involved checking detection ranges, calculating distances, selecting the closest eligible enemy and using the player's recorded path for movement.

We also learned how different parts of a game, such as movement, collision detection, health, power-ups and enemy behaviour, need to work together.

## Team Members

1. **Shams Ali**
2. **Amna Ali**
3. **Ayan Ali**

## Project Information

- **Project Name:** Escape the Grand Line
- **Course:** Programming Fundamentals
- **Programming Language:** C++
- **IDE:** Visual Studio 2022
- **Platform:** Windows

Developed as a first-semester Programming Fundamentals project.
