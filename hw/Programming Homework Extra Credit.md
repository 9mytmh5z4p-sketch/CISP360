# Extra Credit Assignment: Personalized C++ Program with Loops, Files, Arrays, and Pointers
## Assignment Overview

For this extra credit assignment, you will create a complete C++ program based on a creative theme of your choice. The assignment reviews the second half of the course: reliable loops, file input and output, arrays and array algorithms, multidimensional and modern arrays, and pointers. Your program should collect data with a well-controlled loop, save it to a file and read it back, process it with array functions, organize related data in a two-dimensional array and a `std::array`, and traverse and search an array with pointers.
Everyone must meet the same technical requirements, but your theme, greeting, prompts, variable names, function names, data values, and output wording should be personalized. This helps you practice the required C++ concepts while making your program distinct from your classmates' work.
Your program will need these libraries, among others: `<fstream>`, `<array>`, `<cassert>`, `<iomanip>`, and `<limits>`.
Your program must compile, run, and produce output that makes sense for your chosen theme.
## Academic Integrity and AI Use

You may use AI tools to help explain concepts, review error messages, or understand lecture material. You may not use AI to write your program code for you. Your submitted work should reflect your own thinking, theme, structure, variable names, calculations, functions, and output design.
Personalized programs help reduce plagiarism similarity scores. The target plagiarism score is under 50%.
## Common Program Standards (CPS)

Your program must meet the following standards in addition to the tasks assigned in this homework:
- **1.** Your program must compile in a linux environment with a compiler running C++17 or greater. Onlinegdb is the only compiler I know of that does NOT meet this standard.
- **2.** Your program must produce logically consistent output. i.e. no logic errors.
- **3.** Your program must begin with a source file header that includes your name, the date, the assignment, and a short description of the program.
- **4.** Your program must include a program greeting. See earlier assignments for examples.
- **5.** You cannot use .h include files as they are for C, not C++.
- **6.** Functions must use function prototypes. Functions go below main().
- **7.** Your plagiarism score box cannot be red or darker.
- **8.** Global variables are not permitted unless they are constants.
## Technical Requirements: 5 Required Tasks

Your program must complete all 5 tasks below.
## Task 1: Collect Data with a Sentinel Loop, break, and continue
Your program must:

- 1.1. Declare a theme-related built-in array whose capacity is a named constant between 5 and 10, and a separate logical size variable that starts at 0.
- 1.2. Use a sentinel-controlled loop with a priming read to collect whole numbers until the user enters a sentinel value that your prompt states. Choose a sentinel outside the valid range and test for it before the range check. If the user types something that is not a whole number, recover with `cin.fail()`, `cin.clear()`, and `cin.ignore(numeric_limits<streamsize>::max(), '\n')`, display an error message, and prompt again.
- 1.3. Use `continue` to skip any value outside a stated valid range. Before the `continue`, display a specific error message and read the next value. Skipped values are not stored in the array.
- 1.4. Use `break` to stop collecting when the array reaches its capacity, and display a message explaining why input stopped.
- 1.5. Inside the loop, maintain a counter, an accumulator, and a highest-value (or lowest-value) tracker initialized from the first valid value. After the loop, display all three with labels, or a specific message if no valid values were entered.

Tip: a function that reads one whole number with the recovery in 1.2 lets you reuse it for the priming read and every later read.
A single run cannot end both at the sentinel and at capacity, so the capacity stop (1.4) and the no-valid-values message (1.5) may be verified from your source code.
## Task 2: Save and Reload Data with File I/O and Assertions

Your program must:

- 2.1. Open an `ofstream` for a theme-related text file. If it fails to open, display a specific error message; otherwise write every value stored in Task 1 to the file, one value per line.
- 2.2. Close the output file, then open the same file with an `ifstream`. If it fails to open, display a specific error message. Skip the read-back in 2.3 and 2.4 if either file failed to open.
- 2.3. Read the values back with a loop controlled by the read operation itself, such as `while (inFile >> value)`, and count the values read.
- 2.4. Use `assert` from `<cassert>` to verify one assumption that must be true when the program is correct, such as the number of values read equaling the number of values written. Add a comment immediately before the `assert` stating the assumption it checks.
- 2.5. Display the values read from the file with a label that includes the file name.
## Task 3: Process Parallel Arrays with Functions and Algorithms

Your program must:

- 3.1. Declare two parallel built-in arrays that share a named capacity: one `string` array of theme-related names and one numeric array of related values, holding at least five records. The records may be initialized in code or entered by the user.
- 3.2. Write a function that receives the numeric array and its logical size and returns the average. Include a comment above the function stating what it returns (or asserts) when the size is 0. Call it from main() and display the average with a label.
- 3.3. Write a linear search function that returns the index of the first matching name, or `-1` if the name is not found. Call it twice: once for a name that is in the array and once for a name that is not. The names may be entered by the user or chosen in main(). Use each returned index to display the matching record from both arrays, or a specific "not found" message.
- 3.4. Write a function that returns the index of the highest (or lowest) value, then use that index to display the full record from both arrays.
- 3.5. Mark every Task 3 array parameter `const` when the function does not change the array, and pass the logical size as a separate parameter to every Task 3 array function.
## Task 4: Use a Two-Dimensional Array and std::array

Your program must:

- 4.1. Declare a two-dimensional built-in array of theme-related data, with named constants for rows and columns, at least three rows and four columns, and nested-brace initialization.
- 4.2. Use nested loops to display the array as a table with row and column labels, aligned with `setw`.
- 4.3. Write a function that receives the two-dimensional array (declare the parameter with its column constant, for example `const int grid[][COLS]`) and the number of rows, uses nested loops to calculate the grand total, and returns it. Display the result in main() with a label.
- 4.4. Declare a `std::array` of at least five theme-related values listed in sorted order. Pass it by `const` reference to a function that uses `.size()` and `.at()` to calculate a result, and display that result in main() with a label.
- 4.5. Use binary search (low, high, and middle indexes) on the sorted `std::array` to look for a user-entered whole number, using the same `cin.fail()` recovery as 1.2, and display either the index where it was found or a specific "not found" message.
## Task 5: Traverse and Search an Array with Pointers

Your program must:

- 5.1. Write a function that receives two pointer-to-const parameters (for example, `const int* begin` and `const int* end`), where `end` points one past the last element. It uses a pointer, `++`, and `!=` to display every element without subscripts (`[]`).
- 5.2. Call the function from main() twice: once for an entire theme-related array, and once for a subrange that starts after the first element. Use pointer subtraction (`end - begin`) to display how many elements each call covers.
- 5.3. Write a search function that returns a pointer to the first element that matches a target, or `nullptr` if none matches. Include a comment stating that `nullptr` means "not found."
- 5.4. Call the search function twice from main(): once with a target that is in the array and once with a target that is not. Check each returned pointer against `nullptr` before dereferencing it. Display the matching value and its index, calculating the index with pointer subtraction from the start of the array (for example, `found - arrayName`), or display a specific "not found" message.
- 5.5. Write a function with a non-`const` pointer parameter that changes one element of the caller's array through the pointer. Call it with the address of a chosen element, and display the array in main() before and after the call to show the change.
## Submission Requirements

Submit your completed program to Canvas. See the syllabus for submission and late-policy details.
Before uploading:
- **1.** Make sure your program compiles.
- **2.** Run your program and confirm the output is logically correct.
- **3.** Rename your source file from .cpp to .txt.
- **4.** Upload the .txt file to Canvas.

Your instructor will download submissions and compile/execute them. Program output may be appended to the end of your submitted source file as a comment. Programs that do not compile will receive significant point deductions. This assignment is due on the last day of finals week, **12/17/26**.

## Late Policy

This assignment cannot be turned in late.

## Final Reminder

This extra credit assignment pulls together material from the second half of the course: loops, files, arrays, and pointers. The technical requirements are the same for everyone, but the theme and design should be yours.
Use AI only for support with concepts, error messages, or reviewing lecture ideas. Do not use AI to write your program code.
