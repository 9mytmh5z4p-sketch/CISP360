// stack_or_heap.cpp -- What's the Output? Stack or Heap? (Lecture 14.02 activity after new and delete)
// At the marked line, where does each variable, and each object a pointer leads to, live?
#include <iostream>
using namespace std;

int main()
{
    int count = 3;
    double prices[4] = {1.50, 2.00, 3.25, 4.00};
    int* bonus = new int{10};
    int* scores = new int[count]{90, 85, 77};
    double* temperature = new double{98.6};
    char grades[3] = {'A', 'B', 'C'};

    delete temperature;
    temperature = nullptr;

    cout << *bonus + scores[0] << " " << prices[2] << " " << grades[1] << endl;

    // <-- Where does each one live at this point?

    delete bonus;
    bonus = nullptr;
    delete[] scores;
    scores = nullptr;
    return 0;
}
