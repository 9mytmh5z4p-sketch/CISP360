# 16.01: slides cut on Dec 6, 2026 (75-minute class)

Near-duplicates and image-only slides removed from the deck, kept for reference. Paste any back between `---` separators, followed by `<!-- Slide X -->`, then renumber.

---

## Free Functions Cannot Enforce Exclusive Access

+ Free functions can encourage correct transitions.
+ Public structure members remain directly writable.
+ Documentation describes the boundary but cannot enforce it.

---

## The Exposed-State Problem

+ A public structure cannot prevent clients from bypassing its operations.
+ Structures and free functions can describe the boundary but cannot enforce it.

---

## “Abstract” Does Not Mean Vague

+ Abstraction keeps the details needed to use a value correctly.
+ It postpones details that clients do not need.
+ The interface must still specify precise behavior.

---

## Data Structure Versus ADT

| Data Structure | Abstract Data Type |
|---|---|
| Organizes stored data | Specifies values and behavior |
| Array or vector | Stack or queue |
| Implementation choice | Client-facing contract |

---

## One class, many objects {.smaller}

```{.cpp}
class Car {
    // members defined here
};

Car mustang;   // Green, Ford, Mustang, Gasoline
Car prius;     // Red, Toyota, Prius, Electric
Car golf;      // Blue, Volkswagen, Golf, Diesel
```

::: notes
Same class, three distinct objects — each holding different data. This mirrors what students already know from scalars: int x; int y; is the same type with different values. The class is declared once; objects are created as needed.
[Graphic suggestion: Car class at top with arrows down to three car icons (green/red/blue), each labeled with make/model/fuel.]
:::

---

## {background-image="images/structured_programming.png" background-size="contain" background-position="center" background-repeat="no-repeat"}

---

## {background-image="images/similar_objects.png" background-size="contain" background-position="center" background-repeat="no-repeat"}

::: {.absolute top=30 left=0 width="100%" style="text-align: center; font-size: 0.4em; font-weight: 700;"}
A class is a blueprint for many similar objects.
:::

---

## {background-image="images/diff_objects.png" background-size="contain" background-position="center" background-repeat="no-repeat"}

::: {.absolute top=30 left=0 width="100%" style="text-align: center; font-size: 0.4em; font-weight: 700;"}
A class can also turn out different but related objects.
:::

---

## Summary {.smaller}

+ OOP organizes programs around objects — things that own their own data and behavior.
+ Declare a class once; create as many objects as needed — just like any other type.

---

## {background-image="images/access.png" background-size="contain" background-position="center" background-repeat="no-repeat"}

---

## Summary {.smaller}

+ A class groups data (`private`) and behavior (`public`) under one type name.
+ Outside code interacts only through the public interface — the class controls its own data.

---

## What is a method? {.smaller}

+ A **method** is a function that belongs to a class — it is always called on an object and has direct access to all of the class's private members.
+ Methods define what an object can *do*; data members define what an object *knows*.
+ Syntax: `object.methodName(arguments)` — the dot ties the call to a specific object instance.

---

## Inline definition {.smaller}

```{.cpp}
class StopLight {
private:
    bool isPowered = false;
public:
    bool getState() const { return isPowered; }  // inline — body here
    void powerOn();                              // prototype only
    void powerOff();                             // prototype only
};
```

::: notes
getState() is short enough to live inline. powerOn() and powerOff() are declared with prototypes — their bodies will be written outside. The class definition now reads like a clean public interface.
:::

---

## Summary {.smaller}

+ Member functions can be defined inline (inside the class body) or outside using `ClassName::method()`.
+ Accessors (getters) read private data — always `const`. Mutators (setters) modify it and can validate before storing.

---

## Creating and using objects {.smaller}

```{.cpp}
#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    string title;
    void setTitle(string t)  { title = t; }
    string getTitle() const  { return title; }
};
```

::: notes
Book is a class with one private-ish member (left public here for simplicity) and two inline methods. Students have seen this shape before with structs — the difference is methods instead of plain member access.
:::

---

## Objects interacting {.smaller}

```{.cpp}
class Book {
public:
    string title;
    void setTitle(string t)  { title = t; }
    string getTitle() const  { return title; }
};

class Library {
public:
    Book books[10];
    int  count = 0;
    void addBook(const Book& b)  { books[count++] = b; }
    void showBooks() const {
        for (int i = 0; i < count; i++)
            cout << "- " << books[i].getTitle() << "\n";
    }
};

int main() {
    Book b1, b2;
    b1.setTitle("C++ for Beginners");
    b2.setTitle("Learn Programming with C++");

    Library lib;
    lib.addBook(b1);
    lib.addBook(b2);
    lib.showBooks();
    return 0;
}
```

::: notes
Library holds an array of Book objects and a count. addBook stores a Book; showBooks loops and calls getTitle() on each element. This is the interacting-objects pattern: one class uses another as a building block. main() creates both book objects and the library in the same scope — no cross-slide dependency.
:::

---

## Summary {.smaller}

+ Create objects the same way you create any variable: `ClassName variableName;`
+ Objects interact by passing each other as arguments and calling each other's public methods.
