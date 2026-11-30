// room_struct_lab.cpp -- Coding Lab: Rooms as Structures (Lecture 15.02)
//
// Solution: three Room structures connected by pointers. The player walks
// north and south with an arrow-operator pointer, the way a text adventure
// moves between rooms.
//
// Sample run (input: n n s q):
//   == Gate ==  ...  You visited 3 of 3 rooms.

#include <iostream>
#include <string>
using namespace std;

struct Item
{
    string name;          // empty means no item
    int points = 0;
};

struct Room
{
    string name;
    string description;
    Item item;            // a structure inside a structure
    bool visited = false;
    Room* north = nullptr; // nullptr means no exit that way
    Room* south = nullptr;
};

Room makeRoom(string name, string description);
void connectNorthSouth(Room& lower, Room& upper);
void describeRoom(const Room& room);
void markVisited(Room& room);
int countVisited(const Room& a, const Room& b, const Room& c);

int main()
{
    cout << "Welcome to the Old Keep." << endl;

    Room gate = makeRoom("Gate", "Iron bars rise over a muddy path.");
    Room courtyard = makeRoom("Courtyard", "Weeds push through cracked stones.");
    Room tower = makeRoom("Tower", "Wind whistles through an empty window.");
    courtyard.item = {"brass key", 10};
    tower.item = {"lantern", 5};

    connectNorthSouth(gate, courtyard);
    connectNorthSouth(courtyard, tower);

    Room* current = &gate;
    markVisited(*current);
    describeRoom(*current);

    char move;
    cout << "Move (n, s, q): ";
    cin >> move;
    while (move != 'q')
    {
        Room* next = nullptr;
        if (move == 'n')
        {
            next = current->north;
        }
        else if (move == 's')
        {
            next = current->south;
        }

        if (next != nullptr)
        {
            current = next;
            markVisited(*current);
            describeRoom(*current);
        }
        else
        {
            cout << "You can't go that way." << endl;
        }

        cout << "Move (n, s, q): ";
        cin >> move;
    }

    cout << "You visited " << countVisited(gate, courtyard, tower)
         << " of 3 rooms." << endl;
    return 0;
}

// Build a room with a name and description; other members keep their defaults
Room makeRoom(string name, string description)
{
    Room room;
    room.name = name;
    room.description = description;
    return room;
}

// Link two rooms: upper is north of lower
void connectNorthSouth(Room& lower, Room& upper)
{
    lower.north = &upper;
    upper.south = &lower;
}

// Display the room's name, description, item, and exits
void describeRoom(const Room& room)
{
    cout << endl << "== " << room.name << " ==" << endl;
    cout << room.description << endl;
    if (room.item.name != "")
    {
        cout << "You see: " << room.item.name << " (" << room.item.points
             << " points)" << endl;
    }
    cout << "Exits:";
    if (room.north != nullptr)
    {
        cout << " north";
    }
    if (room.south != nullptr)
    {
        cout << " south";
    }
    cout << endl;
}

// Record that the player has been in this room
void markVisited(Room& room)
{
    room.visited = true;
}

// Count how many of the three rooms have been visited
int countVisited(const Room& a, const Room& b, const Room& c)
{
    int count = 0;
    if (a.visited)
    {
        count++;
    }
    if (b.visited)
    {
        count++;
    }
    if (c.visited)
    {
        count++;
    }
    return count;
}
