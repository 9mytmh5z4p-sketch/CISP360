// rdaa.cpp -- a real dynamically allocated array: grow by one, then shrink by one
#include <iostream>
using namespace std;

int main()
{
    // Build the initial array
    int length = 1;
    int* values = new int[length];
    values[0] = 10;

    for (int i = 0; i < length; i++)
        cout << values[i] << "  ";
    cout << '\n';

    // Grow by one: allocate, copy, add, release, transfer, update length
    int* temporary = new int[length + 1];
    temporary[0] = values[0];
    temporary[1] = 20;

    delete[] values;
    values = temporary;
    temporary = nullptr;
    length++;

    for (int i = 0; i < length; i++)
        cout << values[i] << "  ";
    cout << '\n';

    // Shrink by one from the right
    temporary = new int[length - 1];
    temporary[0] = values[0];

    delete[] values;
    values = temporary;
    temporary = nullptr;
    length--;

    for (int i = 0; i < length; i++)
        cout << values[i] << "  ";
    cout << '\n';

    // Release the final array
    delete[] values;
    values = nullptr;
    return 0;
}
