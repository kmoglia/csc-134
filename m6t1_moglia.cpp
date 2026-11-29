#include <iostream>
#include <string>
using namespace std;

// CSC 134
// M6T1 - Basic Arrays
// Katherine Moglia
// 11/29/26

// Goal -
// Count the cars that pass a construction site each day (Mon - Fri)
// Part 1 uses a loop but no arrays
// Part 2 uses a loop and an array so we can go back and see each day,
// then prints a simple ASCII bar chart

// declare our functions
void part1();
void part2();

int main() {
    part1();
    cout << endl;
    part2();
    return 0;
}

// define functions
void part1() {
    // Part 1 - loop, no arrays
    cout << "--- Part 1 (no arrays) ---" << endl;
    cout << "Enter the number of cars that passed each day." << endl;

    const int SIZE = 5;
    int day = 0;
    int cars_today;      // current day's count
    int cars_total = 0;  // running total
    double cars_avg = 0; // average per day

    while (day < SIZE) {
        cout << "Day " << day + 1 << ": ";
        cin >> cars_today;
        cars_total += cars_today;
        day++; // move to next day
    }

    cars_avg = (double) cars_total / SIZE;
    cout << "Total = " << cars_total << endl;
    cout << "Average per day = " << cars_avg << endl;
}

void part2() {
    // Part 2 - loop plus arrays
    // one array for the day names, one for the car counts
    cout << "--- Part 2 (arrays) ---" << endl;
    cout << "Enter the number of cars that passed each day." << endl;

    const int SIZE = 5;
    string days[SIZE] = {"Mon", "Tue", "Wed", "Thu", "Fri"};
    int cars[SIZE] = {0, 0, 0, 0, 0}; // start each day at 0
    int cars_today;
    int cars_total = 0;
    double cars_avg = 0.0;

    // get each day's count and add it to that day's array value
    for (int i = 0; i < SIZE; i++) {
        cout << days[i] << ": ";
        cin >> cars_today;
        cars[i] += cars_today;
    }

    // find the total
    for (int i = 0; i < SIZE; i++) {
        cars_total += cars[i];
    }
    cars_avg = (double) cars_total / SIZE;

    // print the full week in table format
    cout << endl;
    cout << "Day\tCars" << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << days[i] << "\t" << cars[i] << endl;
    }
    cout << "Total = " << cars_total << endl;
    cout << "Average per day = " << cars_avg << endl;

    // ASCII bar chart - each * is 10 cars
    const int SCALE = 10;
    cout << endl;
    cout << "Cars per day (each * = " << SCALE << " cars)" << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << days[i] << " | ";
        for (int j = 0; j < cars[i] / SCALE; j++) {
            cout << "*";
        }
        cout << " " << cars[i] << endl;
    }
}
