// room_struct_lab_starter.cpp -- Coding Lab: Rooms as Structures (Lecture 15.02)
//
// Starter file: struct Item and countVisited are written for you.
// Follow TODO 1-6. The finished program connects three rooms with pointers
// and lets the player walk north and south, like a text adventure.

#include <iostream>
#include <string>
using namespace std;

struct Item
{
    string name;          // empty means no item
    int points = 0;
};

// TODO 1: Define struct Room with these members, in this order:
//         string name; string description; Item item;
//         bool visited (default false);
//         Room* north and Room* south (both default nullptr = no exit).

// TODO 2: Add prototypes for the functions you write below main:
//         Room makeRoom(string name, string description);
//         void connectNorthSouth(Room& lower, Room& upper);
//         void describeRoom(const Room& room);
//         void markVisited(Room& room);
// Then uncomment the countVisited prototype and definition (they need Room).
// int countVisited(const Room& a, const Room& b, const Room& c);

int main()
{
    cout << "Welcome to the Old Keep." << endl;

    // TODO 3: Build three rooms with makeRoom:
    //   Gate       "Iron bars rise over a muddy path."
    //   Courtyard  "Weeds push through cracked stones."
    //   Tower      "Wind whistles through an empty window."
    // Give the Courtyard a brass key (10 points) and the Tower a lantern (5).
    // Connect Gate -> Courtyard -> Tower going north.

    // TODO 4: Make Room* current point to the Gate, mark it visited,
    //         and describe it.

    // TODO 5: Loop until the player enters q. For n or s, follow
    //         current->north or current->south. If that pointer is nullptr,
    //         print "You can't go that way." Otherwise move, mark the new
    //         room visited, and describe it.

    // TODO 6: Report "You visited X of 3 rooms." using countVisited.

    return 0;
}

// TODO 2 (continued): define makeRoom, connectNorthSouth, describeRoom,
// and markVisited here. describeRoom shows the name, the description,
// the item (only if its name is not empty), and the exits.

// Count how many of the three rooms have been visited
// int countVisited(const Room& a, const Room& b, const Room& c)
// {
//     int count = 0;
//     if (a.visited)
//     {
//         count++;
//     }
//     if (b.visited)
//     {
//         count++;
//     }
//     if (c.visited)
//     {
//         count++;
//     }
//     return count;
// }
