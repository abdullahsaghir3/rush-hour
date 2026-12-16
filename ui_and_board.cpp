// Name: Abdullah Saghir
// Student ID: 260201105
// Section: <Your Section>
// File: ui_and_board.cpp (Menu, 20x20 Board, Obstacles & 3-5 Passengers)

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

const int GRID_SIZE = 20;
const int CELL_ROAD = 0;
const int CELL_BUILDING = 1;
const int MIN_PASSENGERS = 3;
const int MAX_PASSENGERS = 5;
const int MAX_OBSTACLES = 12;

struct Point {
    int row;
    int col;
};

struct Passenger {
    int row;
    int col;
    bool pickedUp;
};

string chooseTaxiColor() {
    int choice = 0;
    while (true) {
        cout << "1. Yellow Taxi\n2. Red Taxi\n3. Random Taxi\nChoice (1-3): ";
        if (cin >> choice && choice >= 1 && choice <= 3) {
            break;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input.\n";
    }

    if (choice == 3) {
        choice = (rand() % 2) + 1;
    }
    return (choice == 1) ? "YELLOW" : "RED";
}

void buildBoard(int* grid) {
    for (int r = 0; r < GRID_SIZE; r++) {
        for (int c = 0; c < GRID_SIZE; c++) {
            if (r % 4 == 0 || c % 4 == 0 || r == GRID_SIZE - 1 || c == GRID_SIZE - 1) {
                grid[r * GRID_SIZE + c] = CELL_ROAD;
            } else {
                grid[r * GRID_SIZE + c] = CELL_BUILDING;
            }
        }
    }
    grid[0] = CELL_ROAD;
}

bool isValidRoadCell(const int* grid, int r, int c) {
    if (r < 0 || r >= GRID_SIZE || c < 0 || c >= GRID_SIZE) return false;
    return grid[r * GRID_SIZE + c] == CELL_ROAD;
}

bool hasPoint(const Point arr[], int count, int r, int c) {
    for (int i = 0; i < count; i++) {
        if (arr[i].row == r && arr[i].col == c) return true;
    }
    return false;
}

bool hasPassenger(const Passenger arr[], int count, int r, int c) {
    for (int i = 0; i < count; i++) {
        if (arr[i].row == r && arr[i].col == c) return true;
    }
    return false;
}

void placeObstacles(const int* grid, Point obstacles[], int& obsCount) {
    obsCount = 0;
    for (int tries = 0; tries < 500 && obsCount < MAX_OBSTACLES; tries++) {
        int r = rand() % GRID_SIZE;
        int c = rand() % GRID_SIZE;
        if ((r == 0 && c == 0) || (r == 0 && c == 1) || (r == 1 && c == 0)) continue;
        if (isValidRoadCell(grid, r, c) && !hasPoint(obstacles, obsCount, r, c)) {
            obstacles[obsCount++] = {r, c};
        }
    }
}

void spawnPassengers(const int* grid, Passenger passengers[], int& passCount,
                     const Point obstacles[], int obsCount) {
    int target = MIN_PASSENGERS + (rand() % (MAX_PASSENGERS - MIN_PASSENGERS + 1)); // 3 to 5
    passCount = 0;
    for (int tries = 0; tries < 600 && passCount < target; tries++) {
        int r = rand() % GRID_SIZE;
        int c = rand() % GRID_SIZE;
        if (r == 0 && c == 0) continue;
        if (isValidRoadCell(grid, r, c) &&
            !hasPoint(obstacles, obsCount, r, c) &&
            !hasPassenger(passengers, passCount, r, c)) {
            passengers[passCount++] = {r, c, false};
        }
    }
}

void drawBoard(const int* grid, int taxiR, int taxiC,
               const Point obstacles[], int obsCount,
               const Passenger passengers[], int passCount) {
    cout << "\n(T=Taxi, X=Obstacle, P=Passenger, #=Building, .=Road)\n";
    for (int r = 0; r < GRID_SIZE; r++) {
        for (int c = 0; c < GRID_SIZE; c++) {
            if (r == taxiR && c == taxiC) cout << "T ";
            else if (hasPassenger(passengers, passCount, r, c)) cout << "P ";
            else if (hasPoint(obstacles, obsCount, r, c)) cout << "X ";
            else if (grid[r * GRID_SIZE + c] == CELL_BUILDING) cout << "# ";
            else cout << ". ";
        }
        cout << "\n";
    }
}

#ifndef COMBINED_GAME
int main() {
    srand(static_cast<unsigned int>(time(0)));

    string taxi = chooseTaxiColor();
    string playerName;
    cout << "Enter player name: ";
    cin >> playerName;

    int* grid = new int[GRID_SIZE * GRID_SIZE];
    buildBoard(grid);

    Point obstacles[MAX_OBSTACLES];
    int obsCount = 0;
    placeObstacles(grid, obstacles, obsCount);

    Passenger passengers[MAX_PASSENGERS];
    int passCount = 0;
    spawnPassengers(grid, passengers, passCount, obstacles, obsCount);

    cout << "\nPlayer: " << playerName << " | Taxi: " << taxi << "\n";
    drawBoard(grid, 0, 0, obstacles, obsCount, passengers, passCount);
    cout << "Passengers: " << passCount << " | Obstacles: " << obsCount << "\n";

    delete[] grid;
    grid = nullptr;
    return 0;
}
#endif