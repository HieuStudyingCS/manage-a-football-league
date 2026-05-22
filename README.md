# Football Tournament Management

## Overview
This is a football tournament management program built with C++ using Object-Oriented Programming (OOP) principles. The goal of this project is to bridge the gap between abstract technical concepts and real-world applications. It simulates the entire flow of a sports tournament, from team registration all the way to the final match.

## Key Features
* **Personnel Management:** Set up and store details for Teams, Managers, and Players (including height, position, and age).
* **Tournament Simulation:**
    * **Group Stage:** Round-robin format. Points are updated automatically (Win: 3 points, Draw: 1 point, Loss: 0 points).
    * **Knockout Stage:** Supports Quarter-finals, Semi-finals, and the Final. Handles the rule that a match must have a definitive winner.
* **Dynamic Leaderboard:** Automatically sorts teams based on the following priority: Total Points -> Goal Difference -> Total Goals.
* **Stat Tracking:** Keeps a history of matches, wins/draws/losses, and goal statistics for each team throughout the tournament.

## System Architecture
The project applies core OOP concepts:
* **Inheritance:** The `Nguoi` (Person) class acts as a base for `HLV` (Manager) and `CauThu` (Player), making the code highly reusable.
* **Polymorphism:** Overriding virtual methods like `nhap()` (input) and `xuat()` (output) to customize how different objects handle data.
* **Encapsulation:** Protecting team data attributes by using getters and setters.
* **Memory Management:** Using pointers and vectors to manage dynamic lists of teams. This ensures that data is properly referenced and synchronized when match scores are updated.

## Setup and Usage

### Prerequisites
* A C++ compiler (GCC/MinGW, Clang, or MSVC) that supports C++11 or higher.
* A terminal or command prompt (set to UTF-8 encoding to display Vietnamese characters correctly if needed).

### Build and Run
1. Clone this repository to your local machine.
2. Open your terminal in the source code folder.
3. Compile the file using the following command:
    ```bash
    g++ -o TournamentManager main.cpp
    ```
4. Run the executable:
    ```bash
    ./TournamentManager
    ```

## Development Standards
If you want to contribute or optimize the code, please follow these guidelines:
* Use unaccented Vietnamese or English for variable and function names.
* Follow the Conventional Commits standard when making new commits (e.g., `feat: add penalty shootout logic`, `fix: correct goal difference calculation`).
* Ensure there are no memory leaks when initializing and deleting pointers.