# 🎮 Guessing Games (C++ Mini Game Suite)

## 🧾 Description

This is a console-based C++ program that offers a collection of simple guessing games through a menu-driven interface. The program includes the following three mini-games:

1. **Higher or Lower**
2. **Paper - Scissors - Rock**
3. **Guess the Numbers**
4. **Quit**

Each game uses random number generation and takes user input with appropriate validation to ensure an interactive and fun experience.

---

## 📋 Menu Overview

When run, the program displays the following options:

Guessing Games

Play Higher or Lower

Play paper - scissors - rock

Guess the numbers

Quit
Enter your choice (1 - 4)

---

## 🕹️ Game Instructions

### 1. Play Higher or Lower

- Two random numbers between **1 and 20** are generated.
- The first number is shown.
- You guess if the next number will be **Higher (H)** or **Lower (L)**.
- If your guess is correct, you win!

### 2. Paper - Scissors - Rock

- The computer picks randomly between:
  - 1 = Paper
  - 2 = Scissors
  - 3 = Rock
- You enter your move: **P, S, or R**.
- Game logic follows:
  - Scissors beats Paper
  - Rock beats Scissors
  - Paper beats Rock

### 3. Guess the Numbers

- Three random numbers between **0 and 9** are generated.
- You guess three numbers.
- Program checks for:
  - Exact order match
  - All numbers matching in any order
  - Two numbers matching
  - One number matching
  - No matches

### 4. Quit

- Ends the program.

---

## ✅ Input Validation

- Invalid menu choices are rejected.
- Only valid characters for each game are accepted:
  - H/L for Higher or Lower
  - P/S/R for Rock-Paper-Scissors
  - 0–9 for number guessing

---

## 🛠️ Technologies Used

- C++ (Standard Library)
- `iostream`, `iomanip`, `cstdlib`, `ctime` headers

---

## 📦 How to Compile and Run

```bash
g++ -o guessing_games mini_game_suite.cpp
./guessing_games
```
## 🙌 Credits
Developed by: Syeda Irha Azhar Kazmi
Feel free to modify and enhance this project!

## 📄 License
This project is for educational and personal use.
