// book_struct_exercise.cpp -- Coding Exercise: Struct Skills (Lecture 15.02)
//
// Solution: one Book structure (with a nested Date) exercised five ways:
// default values, aggregate initialization, changing it through a
// reference, reaching it through a pointer, and an array of structures.

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Date
{
    int month = 1;
    int day = 1;
    int year = 2000;
};

struct Book
{
    string title;
    string author;
    int pages = 0;
    double price = 0.0;
    Date published;           // a structure inside a structure
};

void showBook(const Book& book);
void applyDiscount(Book& book, double percent);
double totalPrice(const Book shelf[], int count);

int main()
{
    cout << fixed << setprecision(2);

    // 1. Default member values
    Book blank;
    cout << "A blank book:" << endl;
    showBook(blank);

    // 2. Aggregate initialization, including the nested Date
    Book favorite{"The Lighthouse Keeper", "Mara Quinn", 312, 14.99, {4, 9, 2019}};
    cout << endl << "Favorite:" << endl;
    showBook(favorite);

    // 3. Change a structure through a reference parameter
    applyDiscount(favorite, 20);
    cout << endl << "After a 20% discount: $" << favorite.price << endl;

    // 4. A pointer to a structure uses ->
    Book* current = &favorite;
    current->pages += 12;
    cout << current->title << " now has " << current->pages << " pages." << endl;

    // 5. An array of structures
    const int SHELF_SIZE = 3;
    Book shelf[SHELF_SIZE] = {
        favorite,
        {"River Clock", "Dev Sharma", 284, 9.50, {5, 12, 1992}},
        {"Field Notes", "Ada Park", 96, 4.25, {1, 15, 2024}}
    };
    cout << endl << "Shelf:" << endl;
    for (int i = 0; i < SHELF_SIZE; i++)
    {
        cout << "  " << shelf[i].title << " ($" << shelf[i].price << ")" << endl;
    }
    cout << "Shelf total: $" << totalPrice(shelf, SHELF_SIZE) << endl;

    return 0;
}

// Display every member, including the nested date
void showBook(const Book& book)
{
    cout << "  Title:     " << book.title << endl;
    cout << "  Author:    " << book.author << endl;
    cout << "  Pages:     " << book.pages << endl;
    cout << "  Price:     $" << book.price << endl;
    cout << "  Published: " << book.published.month << "/"
         << book.published.day << "/" << book.published.year << endl;
}

// Lower the caller's price by percent
void applyDiscount(Book& book, double percent)
{
    book.price = book.price * (100 - percent) / 100;
}

// Add up the prices of every book on the shelf
double totalPrice(const Book shelf[], int count)
{
    double total = 0.0;
    for (int i = 0; i < count; i++)
    {
        total += shelf[i].price;
    }
    return total;
}
