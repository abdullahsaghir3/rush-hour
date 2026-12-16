// Name: Abdullah Saghir
// Student ID: 260201105
// Section: <Your Section>
// File: leaderboard.cpp (Top-5 Leaderboard with highscores.txt)

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_LEADERS = 5;

int loadLeaderboard(const string &filename, string names[], int scores[])
{
    for (int i = 0; i < MAX_LEADERS; i++)
    {
        names[i] = "---";
        scores[i] = 0;
    }

    ifstream inFile(filename.c_str());
    if (!inFile.is_open())
    {
        return 0;
    }

    int count = 0;
    while (count < MAX_LEADERS && (inFile >> names[count] >> scores[count]))
    {
        count++;
    }

    inFile.close();
    return count;
}

void sortLeaderboard(string names[], int scores[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (scores[j] < scores[j + 1])
            {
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

void displayLeaderboard(const string names[], const int scores[], int count)
{
    cout << "\n===== TOP 5 LEADERBOARD =====\n";
    if (count == 0)
    {
        cout << "No high scores yet.\n";
    }
    else
    {
        for (int i = 0; i < count; i++)
        {
            cout << (i + 1) << ". " << names[i] << " - " << scores[i] << "\n";
        }
    }
    cout << "=============================\n\n";
}

void updateLeaderboard(const string &filename, string names[], int scores[], int &count,
                       const string &playerName, int newScore)
{
    if (count < MAX_LEADERS)
    {
        names[count] = playerName;
        scores[count] = newScore;
        count++;
    }
    else if (newScore > scores[MAX_LEADERS - 1])
    {
        names[MAX_LEADERS - 1] = playerName;
        scores[MAX_LEADERS - 1] = newScore;
    }
    else
    {
        return;
    }

    sortLeaderboard(names, scores, count);

    ofstream outFile(filename.c_str());
    if (!outFile.is_open())
    {
        cout << "Could not save " << filename << "\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        outFile << names[i] << " " << scores[i] << "\n";
    }
    outFile.close();
}

#ifndef COMBINED_GAME
int main()
{
    string names[MAX_LEADERS];
    int scores[MAX_LEADERS];
    int count = loadLeaderboard("highscores.txt", names, scores);
    sortLeaderboard(names, scores, count);
    displayLeaderboard(names, scores, count);
    return 0;
}
#endif