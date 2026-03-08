#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// src/main.cpp

namespace {

std::string toUpper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

bool isFiveLettersAlpha(const std::string& s) {
    if (s.size() != 5) return false;
    for (unsigned char c : s) {
        if (!std::isalpha(c)) return false;
    }
    return true;
}

std::vector<std::string> loadWords(const std::string& path) {
    std::ifstream in(path);
    if (!in) return {};

    std::vector<std::string> words;
    std::string line;
    while (std::getline(in, line)) {
        line.erase(std::remove_if(line.begin(), line.end(),
                                  [](unsigned char c) { return std::isspace(c); }),
                   line.end());

        line = toUpper(line);
        if (isFiveLettersAlpha(line)) words.push_back(line);
    }
    return words;
}

std::string generateFeedback(const std::string& secret, const std::string& guess) {
    std::string feedback = "-----";
    std::vector<bool> secretMatched(5, false);
    std::vector<bool> guessMatched(5, false);

    for (int i = 0; i < 5; i++) {
        if (guess[i] == secret[i]) {
            feedback[i] = 'G';
            secretMatched[i] = true;
            guessMatched[i] = true;
        }
    }

    for (int i = 0; i < 5; i++) {
        if (guessMatched[i]) continue;

        for (int j = 0; j < 5; j++) {
            if (!secretMatched[j] && guess[i] == secret[j]) {
                feedback[i] = 'Y';
                secretMatched[j] = true;
                break;
            }
        }
    }

    return feedback;
}

std::string pickRandomWord(const std::vector<std::string>& words) {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<std::size_t> dist(0, words.size() - 1);
    return words[dist(gen)];
}

}  // namespace

int main() {
    std::vector<std::string> words = loadWords("words.txt");
    if (words.empty()) {
        words = {"APPLE", "BANJO", "CRANE", "PLANE", "MOUSE", "ZEBRA", "WATER", "CHAIR", "GHOST", "STORM"};
    }

    const std::string secret = pickRandomWord(words);

    std::cout << "===== WORDLE (C++ Console Version) =====\n";
    std::cout << "Guess the 5-letter word. You have 6 attempts.\n";
    std::cout << "Feedback: G=correct spot, Y=wrong spot, -=not in word\n\n";

    int attempts = 6;

    while (attempts > 0) {
        std::cout << "Enter your guess: ";
        std::string guess;
        if (!(std::cin >> guess)) {
            std::cout << "\nGoodbye!\n";
            return 0;
        }

        guess = toUpper(guess);

        if (!isFiveLettersAlpha(guess)) {
            std::cout << "Invalid guess. Enter exactly 5 letters.\n\n";
            continue;
        }

        if (guess == secret) {
            std::cout << "Congratulations! You guessed the word: " << secret << "\n";
            return 0;
        }

        std::string feedback = generateFeedback(secret, guess);
        attempts--;

        std::cout << "Feedback: " << feedback << "\n";
        std::cout << "Attempts remaining: " << attempts << "\n\n";
    }

    std::cout << "Game Over! The correct word was: " << secret << "\n";
    return 0;
}