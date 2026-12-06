// time_class.cpp -- The Time ADT as a class (Lecture 16.01)
#include <iostream>
#include <iomanip>
using namespace std;

class Time
{
private:
    int hour = 0;      // default member values: every Time starts valid
    int minute = 0;
    int second = 0;

public:
    bool setTime(int h, int m, int s);
    void advanceSecond();
    void print() const;
};

int main()
{
    Time meeting;                    // starts at 00:00:00
    meeting.print();

    meeting.setTime(14, 30, 59);
    meeting.advanceSecond();
    meeting.print();                 // 14:31:00

    if (!meeting.setTime(83, -12, 0))
    {
        cout << "Rejected" << endl;  // meeting is still 14:31:00
    }
    meeting.print();

    // meeting.hour = 83;            // compile error: hour is private
    return 0;
}

// Change the time only if every part is in range
bool Time::setTime(int h, int m, int s)
{
    if (h < 0 || h > 23 || m < 0 || m > 59 || s < 0 || s > 59)
    {
        return false;                // reject; keep the old time
    }
    hour = h;
    minute = m;
    second = s;
    return true;
}

// Move forward one second, rolling over minutes, hours, and midnight
void Time::advanceSecond()
{
    second++;
    if (second == 60)
    {
        second = 0;
        minute++;
    }
    if (minute == 60)
    {
        minute = 0;
        hour = (hour + 1) % 24;
    }
}

// Display as HH:MM:SS
void Time::print() const
{
    cout << setfill('0') << setw(2) << hour << ":"
         << setw(2) << minute << ":" << setw(2) << second << endl;
}
