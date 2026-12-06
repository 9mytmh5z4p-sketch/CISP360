// coding_exercise_pseudodynamic_starter.cpp -- Coding Exercise: A Pseudodynamic Array (Lecture 14.02)
//
// Starter file: the four array functions are already written.
// Your job is main: validate the length, allocate with new[], call the
// functions, and release the array with delete[].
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

    // TODO 1: Repeat the question until length is 0 or more.

    // TODO 2: If length is 0, print "No scores entered." and return 0.

    // TODO 3: Declare int* scores and allocate exactly length ints with new[].

    // TODO 4: Call readScores, then display, average, and highest
    //         (see the sample run for the labels).

    // TODO 5: Release the array with delete[] and set scores to nullptr.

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
