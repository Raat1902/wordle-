# Wordle (C++)

A simple console-based **Wordle** game written in **C++**.

## Features
- Random 5-letter secret word
- 6 attempts
- Feedback per letter:
  - `G` = correct letter, correct position
  - `Y` = correct letter, wrong position
  - `-` = not in the word
- Case-insensitive guesses
- Uses `words.txt` (fallback list included if file is missing)

## Project Structure
```text
wordle-cpp/
├─ src/
│  └─ main.cpp
├─ words.txt
├─ .gitignore
├─ LICENSE
└─ README.md