// Name: Abdullah Saghir
// Student ID: 260201105
// Section: CS07 (A)

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

const int MAX_LEADERS = 5;

// Reads up to 5 names and scores from highscores.txt into parallel arrays
int loadLeaderboard(const string& filename, string names[], int scores[]) {
    // Initialize arrays with default empty values
    for (int i = 0; i < MAX_LEADERS; i++) {
        names[i] = "---";
        scores[i] = 0;
    }

    ifstream inFile(filename.c_str());
    if (!inFile.is_open()) {
        // First run: file does not exist yet, return 0 valid entries
        return 0;
    }

    int count = 0;
    while (count < MAX_LEADERS && (inFile >> names[count] >> scores[count])) {
        count++;
    }

    inFile.close();
    return count;
}

// Sorts leaderboard in descending order (highest score first) using bubble sort
void sortLeaderboard(string names[], int scores[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (scores[j] < scores[j + 1]) {
                int tempScore = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = tempScore;

                string tempName = names[j];
                names[j] = names[j + 1];
                names[j + 1] = tempName;
            }
        }
    }
}

// Displays the top 5 leaderboard on console
void displayLeaderboard(const string names[], const int scores[], int count) {
    cout << "\n========== TOP 5 LEADERBOARD ==========\n";
    if (count == 0) {
        cout << "No high scores yet! Play a game to set the first record.\n";
    } else {
        for (int i = 0; i < count; i++) {
            cout << (i + 1) << ". " << names[i] << " - " << scores[i] << " pts\n";
        }
    }
    cout << "=======================================\n\n";
}

// Updates leaderboard if newScore qualifies, re-sorts, and overwrites highscores.txt
void updateLeaderboard(const string& filename, string names[], int scores[], int& count,
                       const string& playerName, int newScore) {
    if (count < MAX_LEADERS) {
        names[count] = playerName;
        scores[count] = newScore;
        count++;
    } else {
        // Arrays are sorted descending, so index MAX_LEADERS - 1 holds the lowest score
        if (newScore > scores[MAX_LEADERS - 1]) {
            names[MAX_LEADERS - 1] = playerName;
            scores[MAX_LEADERS - 1] = newScore;
        } else {
            return; // Score did not beat top 5
        }
    }

    sortLeaderboard(names, scores, count);

    ofstream outFile(filename.c_str());
    if (!outFile.is_open()) {
        cout << "Error: Could not open " << filename << " for writing.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        outFile << names[i] << " " << scores[i] << "\n";
    }

    outFile.close();
}

// Lets user select Yellow (1), Red (2), or Random (3) taxi
string selectTaxiColor() {
    int choice = 0;
    while (true) {
        cout << "Select Your Taxi:\n";
        cout << "1. Yellow Taxi (Faster, -4 obstacle / -2 car)\n";
        cout << "2. Red Taxi    (Slower, -2 obstacle / -3 car)\n";
        cout << "3. Random Taxi\n";
        cout << "Enter choice (1-3): ";

        if (cin >> choice && choice >= 1 && choice <= 3) {
            break;
        }
        cout << "Invalid input. Please enter 1, 2, or 3.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    if (choice == 3) {
        choice = (rand() % 2) + 1; // Randomly gives 1 or 2
    }

    if (choice == 1) {
        return "YELLOW";
    }
    return "RED";
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    string leaderNames[MAX_LEADERS];
    int leaderScores[MAX_LEADERS];
    int leaderCount = loadLeaderboard("highscores.txt", leaderNames, leaderScores);
    sortLeaderboard(leaderNames, leaderScores, leaderCount);

    int menuOption = 0;
    while (true) {
        cout << "=== RUSH HOUR START MENU ===\n";
        cout << "1. Start New Game\n";
        cout << "2. View Leaderboard\n";
        cout << "3. Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> menuOption)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a valid number.\n\n";
            continue;
        }

        if (menuOption == 2) {
            displayLeaderboard(leaderNames, leaderScores, leaderCount);
        } else if (menuOption == 1) {
            string taxiColor = selectTaxiColor();
            cout << "Assigned Taxi: " << taxiColor << "\n";

            string playerName;
            cout << "Enter your first name (no spaces): ";
            cin >> playerName;

            cout << "\nReady! Player: " << playerName << " | Taxi: " << taxiColor << "\n";

            // Temporary test simulation of a game score to verify leaderboard saving
            int simulatedScore = 0;
            cout << "Enter a test final score to verify leaderboard saving: ";
            cin >> simulatedScore;

            updateLeaderboard("highscores.txt", leaderNames, leaderScores, leaderCount,
                              playerName, simulatedScore);
            displayLeaderboard(leaderNames, leaderScores, leaderCount);
            break;
        } else if (menuOption == 3) {
            cout << "Exiting game.\n";
            break;
        } else {
            cout << "Invalid choice. Try again.\n\n";
        }
    }

    return 0;
}