# ABCU Advising Assistance Program

A C++ command-line tool that helps academic advisors in the ABCU Computer Science department look up courses. It reads the course catalog from a CSV file, prints every course in alphanumeric order, and shows the title and prerequisites of any individual course.

Built for **CS 300: Data Structures and Algorithms — Analysis and Design** (Project Two).

## Features

- **Load** course data from a CSV file whose name the user enters at runtime
- **Validate** the file: each line needs a course number and a title, course numbers must be unique, and every prerequisite must exist in the file
- **Print** all courses sorted alphanumerically by course number, using a hand-written merge sort
- **Look up** a single course, case-insensitively (`csci400` works), and show its prerequisites
- **Handle errors** for invalid menu options, missing files, unknown courses, and using options 2 or 3 before any data is loaded

## Getting Started

### Requirements

- A C++11 (or newer) compiler, such as `g++`, `clang++`, or MSVC

### Build

```bash
g++ -std=c++11 -Wall -o ProjectTwo ProjectTwo.cpp
```

### Run

```bash
./ProjectTwo        # Linux / macOS
ProjectTwo.exe      # Windows
```

When asked for a file name, enter `ABCU_Advising_Program_Input.csv`, or the path to your own course file.

## Sample Session

```
Welcome to the course planner.

  1. Load Data Structure.
  2. Print Course List.
  3. Print Course.
  9. Exit

What would you like to do? 1
Enter the course data file name: ABCU_Advising_Program_Input.csv
8 courses loaded successfully.

What would you like to do? 2
Here is a sample schedule:

CSCI100, Introduction to Computer Science
CSCI101, Introduction to Programming in C++
CSCI200, Data Structures
CSCI300, Introduction to Algorithms
CSCI301, Advanced Programming in C++
CSCI350, Operating Systems
CSCI400, Large Software Development
MATH201, Discrete Mathematics

What would you like to do? 3
What course do you want to know about? csci400
CSCI400, Large Software Development
Prerequisites: CSCI301, CSCI350

What would you like to do? 9
Thank you for using the course planner!
```

The menu prints again after each action. It is shown only once above to keep the sample short.

## Input File Format

Each line is one course. The course number and title are required, followed by zero or more prerequisite course numbers:

```
CSCI300,Introduction to Algorithms,CSCI200,MATH201
CSCI100,Introduction to Computer Science,,
```

## Design

### Data structure: vector

Each course is stored as a `Course` struct (number, title, and a list of prerequisites) inside a `std::vector<Course>`. In Project One I compared a vector, a hash table, and a binary search tree, and chose the vector because:

- it has the simplest storage and the lowest memory overhead
- it gives a predictable worst-case load time
- for a department-sized catalog, linear lookups and sorting on request are fast enough

### Algorithms

| Operation | Approach | Worst-case time |
|---|---|---|
| Load file | Read with two-pass validation (parse, then check prerequisites) | O(n²) |
| Print course list | Merge sort on a vector of pointers, then print | O(n log n) |
| Look up a course | Linear search | O(n) |

*n = number of courses. The load is O(n²) because each duplicate and prerequisite check is a linear search through the vector.*

The sort works on pointers, so the stored data is never reordered. Loading reads into a temporary vector and replaces the stored data only when the whole file is valid, so a bad file never wipes out data that was already loaded.

## Project Structure

```
.
├── ProjectTwo.cpp                    # Full program, a single source file
├── ABCU_Advising_Program_Input.csv   # Sample course data
└── README.md
```

## Reflection

**What problem was I solving?** Advisors needed a fast way to see the full course list in order and to check which courses a student must take before enrolling in another.

**How did I approach it?** I started from the requirements and wrote pseudocode for three candidate data structures, then analyzed each one's runtime and memory before choosing one. Understanding data structures mattered because the choice determines how expensive every load, lookup, and sort will be.

**What roadblocks did I hit?** Real-world input is messy: Windows line endings (`\r`), trailing empty commas, and inconsistent capitalization all broke naive lookups. Trimming and normalizing every field at load time fixed this, and validating prerequisites up front means the rest of the program can trust the data.

**How has this changed how I design software?** I now evaluate the trade-offs between data structures before I write code, instead of defaulting to whatever is most familiar.

**How has it changed how I write programs?** I put more emphasis on maintainability: small single-purpose functions, clear names, in-line comments, and input validation that fails with helpful messages instead of crashing.
