// book_struct_exercise_starter.cpp -- Coding Exercise: Struct Skills (Lecture 15.02)
//
// Starter file: showBook is written for you (commented out until your
// structures exist). Follow TODO 1-7 in order; each one practices one
// structure skill from today's lecture.

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// TODO 1: Define struct Date with int month, day, and year,
//         defaulting to 1, 1, and 2000.
// TODO 2: Define struct Book with string title, string author,
//         int pages (default 0), double price (default 0.0),
//         and Date published.
//         Then uncomment showBook's prototype and definition, and add
//         prototypes for applyDiscount and totalPrice (TODO 5 and 7).
// void showBook(const Book& book);

int main()
{
    cout << fixed << setprecision(2);

    // TODO 3: Declare Book blank; and show it (default values).
    // TODO 4: Create Book favorite with aggregate initialization:
    //         "The Lighthouse Keeper", "Mara Quinn", 312, 14.99, {4, 9, 2019}
    //         and show it.
    // TODO 5: Write void applyDiscount(Book& book, double percent), call it
    //         with favorite and 20, and print favorite's new price.
    // TODO 6: Make Book* current = &favorite; add 12 pages with ->,
    //         and print the new page count.
    // TODO 7: Build Book shelf[3] from favorite, a River Clock book
    //         ("River Clock", "Dev Sharma", 284, 9.50, {5, 12, 1992}), and
    //         ("Field Notes", "Ada Park", 96, 4.25, {1, 15, 2024}).
    //         Display each title and price, then write
    //         double totalPrice(const Book shelf[], int count) and print it.

    return 0;
}

// Display every member, including the nested date
// void showBook(const Book& book)
// {
//     cout << "  Title:     " << book.title << endl;
//     cout << "  Author:    " << book.author << endl;
//     cout << "  Pages:     " << book.pages << endl;
//     cout << "  Price:     $" << book.price << endl;
//     cout << "  Published: " << book.published.month << "/"
//          << book.published.day << "/" << book.published.year << endl;
// }
