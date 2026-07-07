# 💣 Taha's Minesweeper

![C++](https://img.shields.io/badge/Language-C++-blue.svg)
![Raylib](https://img.shields.io/badge/Graphics-Raylib-red.svg)
![Course](https://img.shields.io/badge/Course-Object_Oriented_Programming-brightgreen.svg)

## 📖 About The Project

This project started as a standard freshman-year Object-Oriented Programming (OOP) assignment at Information Technology University (ITU). The original requirement was to build a functional Minesweeper clone using only dynamic memory allocation, structs, and binary file handling within the standard Windows terminal.

While the base terminal program was highly optimized, I am an artist at heart and couldn't settle for a colorless console window. I decided to extend the project purely for my own creative expression. I integrated the **Raylib** graphics library to overhaul the entire experience—building a bespoke 2D GUI, adding interactive hover states, and designing a responsive audio engine. 

As a finishing touch, I implemented a continuous background music stream featuring the theme from my all-time favorite movie, *Interstellar*, to give the game a cinematic feel while playing.

## ✨ Features & Mechanics

* **Dynamic Grid Generation:** Memory-safe 2D dynamic arrays allowing for seamless swapping between three difficulty levels (Easy 9x9, Medium 16x16, Hard 16x30).
* **Safe First-Click Algorithm:** Engineered delayed mine-generation to guarantee the player never hits a mine on their very first move.
* **Recursive Cascading:** A custom queue-based algorithm that instantly clears interconnected empty safe spaces.
* **Chorded Clicking:** Advanced gameplay mechanic allowing players to instantly sweep adjacent tiles if the correct number of flags is placed around a revealed number.
* **State Persistence:** Integrated binary file I/O to save and load mid-game progress, alongside text-based automatic high-score tracking.
* **Custom Engine Overhaul:** Complete transition from `windows.h` console logic to a 60 FPS event-driven game loop handling mouse mapping, custom typography (`.ttf`), texture rendering (`.png`), and active audio streams (`.wav` and `.mp3`).

## 🎮 Controls

| Action | Input |
| :--- | :--- |
| **Reveal Tile** | `Left Click` |
| **Place/Remove Flag** | `Right Click` |
| **Chord Reveal** | `Left Click` (On a numbered tile) |
| **Restart Game** | `R` Key |
| **Return to Menu** | `M` Key |
| **Save & Quit** | `S` Key |

## 📸 Gameplay & Screenshots

*(Drag and drop your gameplay video here)*

### Main Menu
*(Drag and drop a screenshot of the main menu here)*

### Active Gameplay
*(Drag and drop a screenshot of the grid in action here)*

## 🛠️ How to Run / Build

If you want to compile and run this project locally:

1. Clone this repository.
2. Ensure you have **Visual Studio** installed with C++ development tools.
3. This project uses the **Raylib** library. Ensure Raylib is linked in your Visual Studio project properties (Include Directories and Linker Dependencies).
4. **Important:** The executable requires the external asset files to run. Ensure the following files are in the same directory as your `.cpp` file before compiling:
   * `tile.png`
   * `font.ttf` and `font2.ttf`
   * `bgm.mp3`
   * `click.wav`, `flag.wav`, `explosion.wav`, `win.wav`
5. Build and run via the `Local Windows Debugger`.

## 🚀 Key Takeaways
This project was a massive leap from standard terminal logic to active game-loop architecture. It cemented my understanding of manual memory allocation, pointer-to-pointer arrays, mathematical screen-to-grid coordinate mapping, and safe asset un-loading to prevent memory leaks. 

---
*Created by Syed Muhammad Taha Hasnain*
