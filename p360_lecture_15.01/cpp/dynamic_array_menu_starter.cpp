// dynamic_array_menu_starter.cpp -- Coding Exercise: A Real Dynamic Array (Lecture 15.01)
//
// Starter file: getChoice and getScore (input validation) are written for you.
// You write main's menu and the five other functions. Each array function
// replaces the heap array: allocate, copy, release, transfer, update length.
//
// Menu: 1) Add to end   2) Add to front   3) Remove last   4) Quit

#include <iostream>
#include <limits>
using namespace std;

void displayMenu();
int getChoice();
int getScore();
void append(int*& values, int& length, int value);
void addFront(int*& values, int& length, int value);
bool removeLast(int*& values, int& length);
void display(const int* values, int length);

int main()
{
    // TODO 1: Declare int* scores = nullptr and int length = 0 (no array yet).

    // TODO 2: Write a do-while menu loop. Each pass calls displayMenu and
    //         getChoice, then uses a switch:
    //           1 -> append(scores, length, getScore()), then display
    //           2 -> addFront(scores, length, getScore()), then display
    //           3 -> removeLast; display, or say the array is empty
    //           4 -> say goodbye
    //         Repeat until the choice is 4.

    // TODO 3: Release whatever array is left with delete[] and set scores
    //         to nullptr.

    return 0;
}

// TODO 4: Define displayMenu, append, addFront, removeLast, and display
//         below, matching the prototypes above main.

// Read a menu choice from 1 through 4, recovering from bad input
int getChoice()
{
    int choice;
    cout << "Choice: ";
    cin >> choice;
    while (cin.fail() || choice < 1 || choice > 4)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter 1, 2, 3, or 4: ";
        cin >> choice;
    }
    return choice;
}

// Read one score from 0 through 100, recovering from bad input
int getScore()
{
    int score;
    cout << "Score to add: ";
    cin >> score;
    while (cin.fail() || score < 0 || score > 100)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a score from 0 to 100: ";
        cin >> score;
    }
    return score;
}
