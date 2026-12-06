// pointer_errors_exercise.cpp -- Coding Exercise: Break It (Lecture 15.01, Pointer Errors)
//
// This program WORKS: it compiles cleanly and releases every allocation.
// Make ONE change at a time from the Break It slide, predict what will
// happen, compile and run, then undo the change before the next one.
// The comments mark the sections the changes refer to.

#include <iostream>
using namespace std;

int* makeReading(int value);
void showReading(const int* reading);

int main()
{
    cout << "Thermostat log" << endl;

    // Section A: a pointer that starts with a known target
    int target = 70;
    int* setting = &target;
    cout << "Target: " << *setting << endl;

    // Section B: a heap reading created inside a function
    int* reading = makeReading(72);
    showReading(reading);

    // Section C: an owner and an alias
    int* alias = reading;              // borrows; does not own
    showReading(alias);
    delete reading;                    // the owner releases it exactly once
    reading = nullptr;
    alias = nullptr;

    // Section D: a pointer into an inner block
    int* selected = nullptr;
    {
        int outside = 55;
        selected = &outside;
        cout << "Outside: " << *selected << endl;
    }
    selected = nullptr;

    // Section E: replacing a heap value
    int* forecast = new int{68};
    cout << "Forecast: " << *forecast << endl;
    delete forecast;
    forecast = new int{74};
    cout << "New forecast: " << *forecast << endl;
    delete forecast;
    forecast = nullptr;

    // Section F: one heap value per pass of a loop
    for (int hour = 1; hour <= 3; hour++)
    {
        int* sample = new int{60 + hour};
        cout << "Hour " << hour << ": " << *sample << endl;
        delete sample;
    }

    return 0;
}

// Return a new heap int holding value; the caller owns it
int* makeReading(int value)
{
    int* result = new int{value};
    return result;
}

// Display a reading, or a message when there is none
void showReading(const int* reading)
{
    if (reading != nullptr)
    {
        cout << "Reading: " << *reading << endl;
    }
    else
    {
        cout << "No reading" << endl;
    }
}
