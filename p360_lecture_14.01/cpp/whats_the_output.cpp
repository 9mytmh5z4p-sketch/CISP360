// whats_the_output.cpp -- What's the Output? (Lecture 14.01 opening review of 13.02)
// Run to confirm the four answers shown on the answer slide.
#include <iostream>
#include <string>
using namespace std;

void program1();
void program2();
void program3();
void program4();

int main()
{
    program1();
    program2();
    program3();
    program4();
    return 0;
}

void program1()
{
    int score = 80;
    int* ptr = &score;
    *ptr = 95;
    cout << score << " " << *ptr << endl;
}

void program2()
{
    int a = 5;
    int b = 10;
    int* ptr = &a;
    *ptr += 1;
    ptr = &b;
    *ptr += 1;
    cout << a << " " << b << endl;
}

void program3()
{
    int count = 3;
    int* ptr = nullptr;
    if (ptr != nullptr)
    {
        cout << "A ";
    }
    ptr = &count;
    if (ptr != nullptr)
    {
        cout << *ptr << " ";
    }
    *ptr = *ptr * 2;
    cout << count << endl;
}

void program4()
{
    string first = "Ada";
    string second = "Grace";
    string* ptr = &first;
    cout << *ptr << " ";
    ptr = &second;
    *ptr = "Alan";
    cout << first << " " << second << endl;
}
