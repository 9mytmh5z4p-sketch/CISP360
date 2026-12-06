// dynamic_array_menu.cpp -- Coding Exercise: A Real Dynamic Array (Lecture 15.01)
//
// Solution: a menu adds one element to the end or the front, or removes the
// last element. Every change
// replaces the heap array with a new one of exactly the right size:
// allocate, copy, release, transfer ownership, then update the length.
//
// Sample run:
//   1) Add to end   2) Add to front   3) Remove last   4) Quit
//   Choice: 1
//   Score to add: 88
//   Scores (1): 88
//   ...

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
    int* scores = nullptr;   // no array yet: length 0 means nothing allocated
    int length = 0;
    int choice;

    cout << "Welcome to the Dynamic Score Keeper." << endl;

    do
    {
        displayMenu();
        choice = getChoice();

        switch (choice)
        {
            case 1:
                append(scores, length, getScore());
                display(scores, length);
                break;
            case 2:
                addFront(scores, length, getScore());
                display(scores, length);
                break;
            case 3:
                if (removeLast(scores, length))
                {
                    display(scores, length);
                }
                else
                {
                    cout << "Nothing to remove: the array is empty." << endl;
                }
                break;
            case 4:
                cout << "Goodbye." << endl;
                break;
        }
    } while (choice != 4);

    delete[] scores;      // release whatever array is left
    scores = nullptr;
    return 0;
}

// Show the menu choices
void displayMenu()
{
    cout << endl;
    cout << "1) Add to end   2) Add to front   3) Remove last   4) Quit" << endl;
}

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

// Grow the caller's array by one element and store value at the end
void append(int*& values, int& length, int value)
{
    int* temporary = new int[length + 1];
    for (int i = 0; i < length; i++)
    {
        temporary[i] = values[i];
    }
    temporary[length] = value;

    delete[] values;          // safe even when values is nullptr
    values = temporary;
    temporary = nullptr;
    length++;
}

// Grow the caller's array by one element and store value at the front
void addFront(int*& values, int& length, int value)
{
    int* temporary = new int[length + 1];
    temporary[0] = value;
    for (int i = 0; i < length; i++)
    {
        temporary[i + 1] = values[i];   // every old element shifts right one slot
    }

    delete[] values;
    values = temporary;
    temporary = nullptr;
    length++;
}

// Shrink the caller's array by one element; false if it is already empty
bool removeLast(int*& values, int& length)
{
    if (length == 0)
    {
        return false;
    }

    int* temporary = nullptr;  // removing the only element leaves no array
    if (length > 1)
    {
        temporary = new int[length - 1];
    }
    for (int i = 0; i < length - 1; i++)
    {
        temporary[i] = values[i];
    }

    delete[] values;
    values = temporary;
    temporary = nullptr;
    length--;
    return true;
}

// Display the active elements and the current length
void display(const int* values, int length)
{
    cout << "Scores (" << length << "):";
    for (int i = 0; i < length; i++)
    {
        cout << " " << values[i];
    }
    cout << endl;
}
