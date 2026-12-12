# ABCU Advising Assistance Program

A C++ command-line tool that helps academic advisors in the ABCU Computer Science department look up courses. It reads the course catalog from a CSV file, prints every course in alphanumeric order, and shows the title and prerequisites of any individual course.

Built for **CS 300: Data Structures and Algorithms — Analysis and Design** at SNHU.

## Portfolio Contents

| Project | Artifact | Description |
|---|---|---|
| Project One | [Runtime and memory analysis](Project_One_Runtime_Analysis.md) ([original .docx](CS300_Project_One.docx)) | Worst-case runtime and memory comparison of a vector, a hash table, and a binary search tree, with a recommendation |
| Project Two | [ProjectTwo.cpp](ProjectTwo.cpp) | Working C++ program that loads the course data, then sorts and prints the Computer Science course list in alphanumeric order |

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
├── ProjectTwo.cpp                    # Project Two: full program, a single source file
├── ABCU_Advising_Program_Input.csv   # Sample course data
├── Project_One_Runtime_Analysis.md   # Project One: runtime and memory analysis
├── CS300_Project_One.docx            # Project One: original document
└── README.md
```

## Reflection

### What was the problem you were solving in the projects for this course?

The academic advisors in ABCU's Computer Science department needed a tool to help them when they meet with students. They wanted to load the department's course catalog, see every course in alphanumeric order, and look up any course to find its title and prerequisites. Project One was the planning stage, where I designed and analyzed the solution. Project Two was building the working C++ program.

### How did you approach the problem? Consider why data structures are important to understand.

I started with the requirements and wrote pseudocode for the same features using three data structures: a vector, a hash table, and a binary search tree. Then I worked out the worst-case runtime and memory use of each one, line by line. Data structures matter because the choice decides how expensive every operation will be. A hash table gives fast lookups but has to be sorted before printing. A BST prints in order for free, but an already-sorted file can turn it into a long chain with O(n) lookups. A vector is the simplest and has the least overhead. Because the catalog is small, I chose the vector, and I used merge sort to print the list in order.

### How did you overcome any roadblocks you encountered while going through the activities or project?

The biggest problems came from the input file. Windows line endings left a hidden `\r` at the end of each line, some lines ended with empty commas, and users could type course numbers in lower case. All of these made lookups fail. I fixed them by trimming and normalizing every field when the file is loaded, and by validating the whole file before storing anything (every line needs a number and a title, course numbers can't repeat, and every prerequisite has to exist). I also read menu input as whole lines, so typing a letter can't break the input loop. Testing each menu option with good and bad input helped me find these problems early.

### How has your work on this project expanded your approach to designing software and developing programs?

I now analyze before I code. Writing pseudocode and comparing the runtime of several designs first meant I knew the trade-offs going in, and the final program followed the plan closely. I also learned to think about worst cases, such as sorted input or hash collisions, instead of only the typical case, and to match the data structure to the actual size and use of the data.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

I split the program into small functions that each do one job, such as `loadCourses`, `findCourse`, `mergeSort`, and `printCourse`, and I gave them clear names and in-line comments. Keeping all storage behind a few functions makes the program adaptable: switching from the vector to a hash table or a BST would mean changing only those functions, not the menu or the printing code. I also validate input and show clear error messages instead of letting the program crash, so it's easier for both users and future developers to work with.
