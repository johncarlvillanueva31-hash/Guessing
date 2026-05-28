#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

void saveScore(string playerName, int attempts) {
    ofstream file("scores.txt", ios::app);

    if (file.is_open()) {
        file << playerName << " - Attempts: " << attempts << endl;
        file.close();
    }
}

void showScores() {
    ifstream file("scores.txt");
    string line;

    cout << "\n=== Previous Scores ===\n";

    if (file.is_open()) {
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    } else {
        cout << "No scores found.\n";
    }
}

int main() {
    srand(time(0));

    int secretNumber = rand() % 100 + 1;
    int guess;
    int attempts = 0;
    string playerName;

    cout << "===== NUMBER GUESSING GAME =====\n";
    cout << "Enter your name: ";
    getline(cin, playerName);

    cout << "\nI generated a number between 1 and 100.\n";
    cout << "Try to guess it!\n";

    do {
        cout << "\nEnter your guess: ";
        cin >> guess;

        attempts++;

        if (guess > secretNumber) {
            cout << "Too high!\n";
        }
        else if (guess < secretNumber) {
            cout << "Too low!\n";
        }
        else {
            cout << "\nCorrect! You guessed the number in "
                 << attempts << " attempts.\n";

            saveScore(playerName, attempts);
        }

    } while (guess != secretNumber);

    showScores();

    cout << "\nThanks for playing!\n";

    return 0;
}