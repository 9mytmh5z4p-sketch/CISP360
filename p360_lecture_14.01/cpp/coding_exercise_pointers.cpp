// coding_exercise_pointers.cpp -- Coding Exercise: Pointers and Functions (Lecture 14.01)
//
// Part 1 solution: four functions that receive pointers.
//   showScore   reads through a pointer
//   addBonus    writes through a pointer
//   swapValues  writes through two pointers
//   average     reads an array through a pointer plus a size
//
// Expected output:
//   Exam: 85
//   Exam after bonus: 90
//   After swap: exam = 70, quiz = 90
//   Average: 81.25

#include <iostream>

using namespace std;

void showScore(const int* score);
void addBonus(int* score, int bonus);
void swapValues(int* a, int* b);
double average(const int* scores, int size);

int main()
{
    int exam = 85;
    int quiz = 70;

    cout << "Exam: ";
    showScore(&exam);

    addBonus(&exam, 5);
    cout << "Exam after bonus: ";
    showScore(&exam);

    swapValues(&exam, &quiz);
    cout << "After swap: exam = " << exam << ", quiz = " << quiz << endl;

    int scores[4] = {85, 70, 92, 78};
    cout << "Average: " << average(scores, 4) << endl;

    return 0;
}

// Display the int the pointer leads to
void showScore(const int* score)
{
    cout << *score << endl;
}

// Add bonus to the caller's score
void addBonus(int* score, int bonus)
{
    *score += bonus;
}

// Exchange the two ints the pointers lead to
void swapValues(int* a, int* b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Average the first size elements of the caller's array
double average(const int* scores, int size)
{
    int total = 0;
    for (int i = 0; i < size; i++)
    {
        total += scores[i];
    }
    return static_cast<double>(total) / size;
}
