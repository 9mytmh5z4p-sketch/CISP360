# Planning Notes — p360_lecture_15.01

Updated Nov 27, 2026. These notes replace the earlier ones, which described an older 14.02 that used scalar allocations only.

## What 14.02 now covers

- Stack versus heap; scalar `new` and `delete`; the state after `delete`; ownership
- Pseudodynamic memory: stack flavor (review of 12.01) and heap flavor (`new[]` sized at runtime)
- `new[]`/`delete[]` matching, the zero-length policy (length 0 allocates nothing; pointer stays `nullptr`), out-of-bounds access, preserving the base address
- Basic dynamic memory through `rdaa.cpp`: grow by one and shrink by one, with diagrams of each step
- `int*&` parameters (motivated by a pass-by-value prediction), `append` and `removeLast` as functions
- Coding exercise: heap pseudodynamic array with Break It (wrong bound, `delete` vs `delete[]`, missing `delete[]`, moved owning pointer, zero length)

14.02 is deliberately basic. Its Next Time slide promises "Practice with real dynamic memory: growing and shrinking arrays."

## Plan for 15.01: real dynamic memory practice

Open 15.01 with hands-on practice before the pointer-errors topic. Students already know the copy, release, transfer, update-length order and `int*&`; 15.01 should make them do it.

Status (Nov 30, 2026): steps 1 and 2 are built as `topic_0x_coding_exercise.qmd` (slides 4–10), "Coding Exercise: A Real Dynamic Array": a warm-up drawing of the grow step, a menu that adds to the end, adds to the front, and removes the last element, and a five-change Break It. Smart Pointers moved to 15.02 to make room. Starter `cpp/dynamic_array_menu_starter.cpp`, solution `cpp/dynamic_array_menu.cpp`. `resize_grow.svg` and `resize_shrink.svg` are copied into this lecture's `images/`. Steps 3–6 are not built yet.

Suggested sequence:

1. Warm-up retrieval: draw the three states of a grow step (the `resize_grow.svg` picture from 14.02) from memory.
2. Write `append` and `removeLast` from a blank file, then test with 0, 1, and 5 elements.
3. Generalize to `resize(values, length, newLength)` and `min(length, newLength)` copying.
4. Cost: count copies when growing one element at a time (about N²/2).
5. Grow by doubling with separate `capacity` and `length`: completion problem plus the five-append trace. This is where "pseudodynamic" (capacity different from length) returns on the heap.
6. Connect to `vector` (`size()` versus `capacity()`), then to `unique_ptr<int[]>` in the smart-pointers topic.

The leak and cleanup slides already in 15.01 (Overwriting the Only Pointer, Leaks Through Early Returns, Conditional Cleanup Is Fragile, One Cleanup Path) pair naturally with step 2: every resize function is a place to lose the only pointer.

## Slides moved out of 14.02 (ready to reuse)

All code below was compiled and run with g++ and AddressSanitizer. The doubling counts (1,023 copies for 1,000 appends; capacity 1, 2, 4, 4, 8 and 7 copies for five appends) were checked by running the code. The `resize_grow.svg` and `resize_shrink.svg` images are in `p360_lecture_14.02/images/`; copy them into this lecture's `images/` if reused.

## How Many Elements Should Be Copied?

```{.cpp}
int copyCount = length;
if (newLength < length)
    copyCount = newLength;
```

The general rule is `min(length, newLength)`.


---

## Resize to Any Length {.smaller}

```{.cpp}
void resize(int*& values, int& length, int newLength)
{
    if (newLength < 0 || newLength == length)
        return;

    int* temporary = nullptr;
    if (newLength > 0)
        temporary = new int[newLength]{};

    int copyCount = length;
    if (newLength < length)
        copyCount = newLength;

    for (int i = 0; i < copyCount; i++)
        temporary[i] = values[i];

    delete[] values;
    values = temporary;
    length = newLength;
}
```


---

## The Cost of Resizing

- Each resize copies every element that is kept.
- Growing one element at a time to N elements copies 0 + 1 + 2 + ... + (N − 1) values: about N²/2.
- 1,000 one-at-a-time appends copy 499,500 values.
- `new int[n]` by itself does not visit each element; initializing and copying do.


---

## Grow by Doubling {.smaller}

```{.cpp}
if (length == capacity)                 // no spare slot left
{
    int newCapacity = (capacity == 0) ? 1 : capacity * 2;
    int* temporary = new int[newCapacity];
    for (int i = 0; i < length; i++)
        temporary[i] = values[i];
    delete[] values;
    values = temporary;
    temporary = nullptr;
    capacity = newCapacity;
}
values[length] = value;
length++;
```

- Combine both ideas: keep spare capacity (pseudodynamic) and replace the array only when it is full (dynamic).
- 1,000 appends starting from an empty array copy 1,023 values in total, instead of 499,500.
- `vector` grows the same way, geometrically (often by 2 or 1.5, depending on the library): `size()` is the logical length and `capacity()` is the allocation.

::: notes
The `capacity == 0` case follows our zero-length policy: an empty array is `nullptr` with capacity 0, and `0 * 2` would stay 0. Counts were checked by running the loop: doubling resizes at lengths 0, 1, 2, 4, ..., 512, copying 0 + 1 + 2 + ... + 512 = 1,023 values. Students can call `v.size()` and `v.capacity()` on a `vector` to watch the capacity jump.
:::


---

## Your Turn: Finish append {.smaller}

```{.cpp}
void append(int*& values, int& length, int& capacity, int value)
{
    if (length == capacity)
    {
        int newCapacity = (capacity == 0) ? 1 : capacity * 2;
        int* temporary = new int[newCapacity];
        for (________________________)      // (a) copy the kept elements
            ________________________;
        ________________________;           // (b) release the old array
        ________________________;           // (c) transfer ownership
        temporary = nullptr;
        capacity = newCapacity;
    }
    values[length] = value;
    length++;
}
```

- Fill in (a), (b), and (c) on paper. Then trace the next slide.

::: notes
About 5 minutes for this slide and the next together. Answers: (a) `for (int i = 0; i < length; i++)` with `temporary[i] = values[i];` (b) `delete[] values;` (c) `values = temporary;`. Ask why (b) must come after (a) and before (c).
:::


---

## Your Turn: Trace Five Appends {.smaller}

Start with `values = nullptr`, `length = 0`, `capacity = 0`. Call `append` with 10, 20, 30, 40, 50.

| Call | `length` after | `capacity` after | Values copied |
|---|---:|---:|---:|
| `append(..., 10)` | | | |
| `append(..., 20)` | | | |
| `append(..., 30)` | | | |
| `append(..., 40)` | | | |
| `append(..., 50)` | | | |

::: {.fragment}
Answers: length 1, 2, 3, 4, 5; capacity 1, 2, 4, 4, 8; copies 0, 1, 2, 0, 4 (7 in total).
:::

::: notes
Checked by running the completed function. The fourth call copies nothing because a spare slot was left by the third call's doubling; that spare slot is the pseudodynamic idea returning.
:::

