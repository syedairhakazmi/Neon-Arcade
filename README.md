# 🕹️ Neon Arcade

A **C++ arcade game** built with SFML 3 that puts three classic guessing games in one neon styled window.

## 🎮 Games

| Game | How to play |
|:--|:--|
| Higher or Lower | A card from 1 to 20 is shown. Guess whether the hidden card is higher or lower. |
| Rock Paper Scissors | Pick your move and beat the computer. |
| Guess the Numbers | Pick 3 different digits from 0 to 9 and try to match the secret numbers. |

## 📌 Features
* Animated background, page fades and card flip
* Confetti on wins and screen shake on losses
* Sound effects generated in code, with no asset files
* Score, win streak and a saved best score
* Mouse and keyboard controls
* Full screen mode

## 🏆 Scoring

| Result | Points |
|:--|:--|
| Higher or Lower win | 10 |
| Rock Paper Scissors win | 10 |
| Rock Paper Scissors tie | 2 |
| All numbers in exact order | 100 |
| All 3 numbers in the wrong order | 40 |
| 2 numbers match | 15 |
| 1 number matches | 5 |

Each win also earns a bonus of 5 points for every win already in your streak. A loss resets the streak.

## ⌨️ Controls

| Key | Action |
|:--|:--|
| `H` / `L` | Higher or Lower |
| `R` / `P` / `S` | Rock, Paper or Scissors |
| `0` to `9` | Pick digits |
| `Backspace` | Erase a digit |
| `Enter` | Submit guess or play again |
| `Esc` | Return to the menu |
| `F11` | Toggle full screen |

## 🚀 Getting Started

### Requirements
* Windows
* MSYS2 UCRT64 with GCC and SFML 3

Install them from the MSYS2 UCRT64 terminal:
```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml
```

### Build and Run
```bash
g++ -std=c++17 arcade.cpp -o arcade -lsfml-graphics -lsfml-window -lsfml-system -lwinmm
./arcade.exe
```

## 📁 Files

| File | Purpose |
|:--|:--|
| `arcade.cpp` | The complete game |
| `arcade_best.txt` | Created by the game to store your best score |

## 👩‍💻 Author
**Irha Azhar Kazmi**
