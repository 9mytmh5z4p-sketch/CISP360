# Smart Pointers: slides cut from 15.02 (Dec 6, 2026)

The 15.02 topic was trimmed from 36 slides to 12. These are the original slides that were cut or merged, kept for reference. Paste any back into `topic_0_smart_pointers.qmd` between `---` separators, followed by `<!-- Slide X -->`, then renumber.

---

## Smart Pointers Are Objects

+ A smart pointer stores an address and manages an ownership policy.
+ Dereference syntax still provides access to the pointed-to object.
+ The smart-pointer object's lifetime controls its cleanup behavior.

---

## The Smart-Pointer Map

| Type | Ownership model | Default use |
|---|---|---|
| `unique_ptr` | One owner | Preferred dynamic ownership |
| `shared_ptr` | Multiple owners | Genuine shared lifetime |
| `weak_ptr` | Non-owning observer | Observe shared storage safely |

---

## Required Header

```{.cpp}
#include <iostream>
#include <memory>
#include <utility>
using namespace std;
```

+ Smart pointers and their creation helpers are declared in `<memory>`; `move` is declared in `<utility>`.

---

## Empty Smart Pointers

```{.cpp}
unique_ptr<int> score;

if (score) {
    cout << *score << "\n";
}

if (score == nullptr) {
    cout << "No score\n";
}
```

---

## Introducing unique_ptr

```{.cpp}
unique_ptr<int> score(new int{95});
```

+ `score` is the sole owner of the dynamic `int`.
+ Destruction of `score` releases the allocation.
+ Direct use of `new` is valid here, but a helper is preferred.

---

## Using a unique_ptr

```{.cpp}
unique_ptr<int> score = make_unique<int>(95);

cout << *score << "\n";
*score += 5;
cout << *score << "\n";
```

+ Dereferencing accesses the managed object, not the smart pointer itself.

---

## A Complete unique_ptr Example {.smaller}

```{.cpp}
#include <iostream>
#include <memory>
using namespace std;

int main() {
    unique_ptr<double> temperature =
        make_unique<double>(98.6);

    cout << *temperature << "\n";
    *temperature = 101.3;
    cout << *temperature << "\n";

    return 0;
} // automatic cleanup
```

---

## move Means Ownership Transfer

+ A move transfers a resource instead of duplicating it.
+ The destination becomes the owner.
+ The source becomes empty but remains a valid smart-pointer object.

::: notes
[Graphic suggestion: ownership badge moving from source to destination while one allocation remains.]
:::

---

## State After a Move

```{.cpp}
unique_ptr<int> first = make_unique<int>(42);
unique_ptr<int> second = move(first);

cout << boolalpha;
cout << "first owns: " << static_cast<bool>(first) << "\n";
cout << "second owns: " << static_cast<bool>(second) << "\n";
```

---

## Returning a unique_ptr {.smaller}

```{.cpp}
#include <iostream>
#include <memory>
using namespace std;

unique_ptr<int> makeScore(int value);

int main() {
    unique_ptr<int> score = makeScore(95);
    cout << *score << "\n";
    return 0;
}

unique_ptr<int> makeScore(int value) {
    return make_unique<int>(value);
}
```

---

## Replacing a Managed Object

```{.cpp}
unique_ptr<int> score = make_unique<int>(80);

score.reset(new int{95});
cout << *score << "\n";

score.reset(); // release and become empty
```

+ `reset` releases the previous managed object before taking a new one.

---

## Borrowing the Raw Address

```{.cpp}
unique_ptr<int> owner = make_unique<int>(95);
int* observer = owner.get();

cout << *observer << "\n";
```

+ `get()` does not transfer ownership.
+ The observer is valid only while the owner keeps the object alive.

---

## Releasing Ownership Manually

```{.cpp}
unique_ptr<int> owner = make_unique<int>(95);
int* raw = owner.release();

delete raw;
raw = nullptr;
```

+ `release()` returns the address without deleting the object.
+ Manual cleanup responsibility immediately returns.

---

## Managed Heap Array {.smaller}

```{.cpp}
#include <iostream>
#include <memory>
using namespace std;

int main()
{
    int length;
    cout << "How many values? ";
    cin >> length;

    if (length <= 0)
        return 0;

    unique_ptr<int[]> values = make_unique<int[]>(length);
    for (int i = 0; i < length; i++)
        cin >> values[i];

    for (int i = 0; i < length; i++)
        cout << values[i] << '\n';
    return 0;
}
```

---

## Introducing shared_ptr

```{.cpp}
shared_ptr<int> first = make_shared<int>(95);
shared_ptr<int> second = first;
```

+ Both smart pointers own the same object.
+ A reference count records how many shared owners remain.

---

## Creating with make_shared

```{.cpp}
shared_ptr<double> temperature =
    make_shared<double>(98.6);

cout << *temperature << "\n";
cout << temperature.use_count() << "\n";
```

+ Prefer `make_shared` when shared ownership is required.

---

## Copying Shared Ownership

```{.cpp}
shared_ptr<int> first = make_shared<int>(95);
cout << first.use_count() << "\n"; // 1

shared_ptr<int> second = first;
cout << first.use_count() << "\n"; // 2
cout << second.use_count() << "\n"; // 2
```

::: notes
[Graphic suggestion: two owners pointing to one allocation and one control block labeled count 2.]
:::

---

## When Shared Storage Is Released

```{.cpp}
shared_ptr<int> first = make_shared<int>(95);

{
    shared_ptr<int> second = first;
    cout << first.use_count() << "\n"; // 2
}

cout << first.use_count() << "\n"; // 1
```

+ The allocation is released when the final shared owner is destroyed.

---

## The Cost of Shared Ownership

+ A control block stores ownership information and the reference count.
+ Copies must update that count.
+ Use `shared_ptr` only when the design truly requires multiple owners.

---

## Shared-Ownership Cycles

+ Owner A can keep Owner B alive while Owner B keeps Owner A alive.
+ Neither reference count reaches zero.
+ The cycle leaks even though every link uses `shared_ptr`.

::: notes
Keep this conceptual because classes have not yet been developed in depth.
[Graphic suggestion: two objects joined by circular owning arrows, each count held above zero.]
:::

---

## Why weak_ptr Exists

+ `weak_ptr` observes an object managed by `shared_ptr`.
+ Observation does not increase the shared reference count.
+ A weak link can break an ownership cycle.

::: notes
[Graphic suggestion: replace one owning arrow in the cycle with a dashed observer arrow.]
:::

---

## Locking a weak_ptr

```{.cpp}
shared_ptr<int> owner = make_shared<int>(95);
weak_ptr<int> observer = owner;

if (shared_ptr<int> access = observer.lock()) {
    cout << *access << "\n";
}
```

+ `lock()` returns temporary shared ownership if the object still exists.
