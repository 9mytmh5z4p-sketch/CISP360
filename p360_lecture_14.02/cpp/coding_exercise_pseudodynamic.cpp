// coding_exercise_pseudodynamic.cpp -- Coding Exercise: A Pseudodynamic Array (Lecture 14.02)
//
// Part 1 solution: the user chooses the length at runtime; the program allocates
// exactly that many ints on the heap, uses them, and releases them.
//
// Sample run:
//   How many scores? 4
//   Score 1: 88
//   Score 2: 92
//   Score 3: 75
//   Score 4: 80
//   Scores: 88 92 75 80
//   Average: 83.75
//   Highest: 92

#include <iostream>
using namespace std;

void readScores(int scores[], int length);
void display(const int scores[], int length);
double average(const int scores[], int length);
int highest(const int scores[], int length);

int main()
{
    int length;
    cout << "How many scores? ";
    cin >> length;

    while (length < 0)
    {
        cout << "Enter zero or more: ";
        cin >> length;
    }

    if (length == 0)
    {
        cout << "No scores entered." << endl;
        return 0;
    }

    int* scores = new int[length];

    readScores(scores, length);

    cout << "Scores: ";
    display(scores, length);
    cout << "Average: " << average(scores, length) << endl;
    cout << "Highest: " << highest(scores, length) << endl;

    delete[] scores;
    scores = nullptr;
    return 0;
}

// Read one value into each active element
void readScores(int scores[], int length)
{
    for (int i = 0; i < length; i++)
    {
        cout << "Score " << i + 1 << ": ";
        cin >> scores[i];
    }
}

// Display the active elements on one line
void display(const int scores[], int length)
{
    for (int i = 0; i < length; i++)
    {
        cout << scores[i] << " ";
    }
    cout << endl;
}

// Average of the active elements; length must be at least 1
double average(const int scores[], int length)
{
    int total = 0;
    for (int i = 0; i < length; i++)
    {
        total += scores[i];
    }
    return static_cast<double>(total) / length;
}

// Largest active element; length must be at least 1
int highest(const int scores[], int length)
{
    int best = scores[0];
    for (int i = 1; i < length; i++)
    {
        if (scores[i] > best)
        {
            best = scores[i];
        }
    }
    return best;
}
