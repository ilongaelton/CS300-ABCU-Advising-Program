//============================================================================
// Name        : ProjectTwo.cpp
// Description : ABCU Advising Assistance Program (CS 300 Project Two)
//               Loads course data from a CSV file into a vector of Course
//               objects, prints an alphanumeric course list, and prints
//               the title and prerequisites of an individual course.
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

//----------------------------------------------------------------------------
// Data model
//----------------------------------------------------------------------------

// Holds one course: its number, title, and prerequisite course numbers
struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;
};

//----------------------------------------------------------------------------
// String helpers
//----------------------------------------------------------------------------

// Removes leading/trailing whitespace (including '\r' from Windows line endings)
string trim(const string& text) {
    const string whitespace = " \t\r\n";
    size_t start = text.find_first_not_of(whitespace);
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

// Returns an upper-case copy so course lookups are case-insensitive
string toUpper(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

// Splits one CSV line on commas and trims every field
vector<string> splitLine(const string& line) {
    vector<string> fields;
    stringstream stream(line);
    string field;
    while (getline(stream, field, ',')) {
        fields.push_back(trim(field));
    }
    return fields;
}

//----------------------------------------------------------------------------
// Vector operations
//----------------------------------------------------------------------------

// Linear search for a course by number; returns nullptr if not found
const Course* findCourse(const vector<Course>& courses, const string& courseNumber) {
    for (const Course& course : courses) {
        if (course.courseNumber == courseNumber) {
            return &course;
        }
    }
    return nullptr;
}

// Merges two sorted halves [low, mid] and [mid + 1, high] by course number
void merge(vector<const Course*>& items, int low, int mid, int high) {
    vector<const Course*> merged;
    merged.reserve(high - low + 1);

    int left = low;
    int right = mid + 1;

    // Take the smaller course number from either half until one runs out
    while (left <= mid && right <= high) {
        if (items[left]->courseNumber <= items[right]->courseNumber) {
            merged.push_back(items[left++]);
        } else {
            merged.push_back(items[right++]);
        }
    }

    // Copy whatever remains in either half
    while (left <= mid) {
        merged.push_back(items[left++]);
    }
    while (right <= high) {
        merged.push_back(items[right++]);
    }

    // Write the merged result back into the original range
    for (size_t i = 0; i < merged.size(); ++i) {
        items[low + i] = merged[i];
    }
}

// Recursive merge sort: O(n log n) worst case, alphanumeric by course number
void mergeSort(vector<const Course*>& items, int low, int high) {
    if (low >= high) {
        return;
    }
    int mid = low + (high - low) / 2;
    mergeSort(items, low, mid);
    mergeSort(items, mid + 1, high);
    merge(items, low, mid, high);
}

//----------------------------------------------------------------------------
// File loading
//----------------------------------------------------------------------------

// Reads and validates the course file. On success, replaces `courses` and
// returns true. On any error, prints a message, leaves `courses` unchanged,
// and returns false.
bool loadCourses(const string& fileName, vector<Course>& courses) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: could not open file \"" << fileName << "\"." << endl;
        return false;
    }

    vector<Course> loaded;
    string line;
    int lineNumber = 0;
    bool valid = true;

    // Pass 1: parse each line into a Course and check its format
    while (getline(file, line)) {
        ++lineNumber;

        // Strip a UTF-8 byte order mark if the file starts with one
        if (lineNumber == 1 && line.size() >= 3 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);
        }

        line = trim(line);
        if (line.empty()) {
            continue;  // ignore blank lines
        }

        vector<string> fields = splitLine(line);

        // Every line needs at least a course number and a title
        if (fields.size() < 2 || fields[0].empty() || fields[1].empty()) {
            cout << "Error on line " << lineNumber
                 << ": each line needs a course number and a title." << endl;
            valid = false;
            continue;
        }

        Course course;
        course.courseNumber = toUpper(fields[0]);
        course.title = fields[1];

        // Course numbers must be unique
        if (findCourse(loaded, course.courseNumber) != nullptr) {
            cout << "Error on line " << lineNumber << ": duplicate course "
                 << course.courseNumber << "." << endl;
            valid = false;
            continue;
        }

        // Remaining non-empty fields are prerequisites (trailing commas ignored)
        for (size_t i = 2; i < fields.size(); ++i) {
            if (!fields[i].empty()) {
                course.prerequisites.push_back(toUpper(fields[i]));
            }
        }

        loaded.push_back(course);
    }
    file.close();

    // Pass 2: every prerequisite must itself be a course in the file
    for (const Course& course : loaded) {
        for (const string& prereq : course.prerequisites) {
            if (findCourse(loaded, prereq) == nullptr) {
                cout << "Error: prerequisite " << prereq << " for course "
                     << course.courseNumber << " does not exist in the file." << endl;
                valid = false;
            }
        }
    }

    if (!valid) {
        cout << "File was not loaded because of the errors above." << endl;
        return false;
    }
    if (loaded.empty()) {
        cout << "Error: the file contains no courses." << endl;
        return false;
    }

    courses = loaded;  // replace previously stored data only on success
    cout << courses.size() << " courses loaded successfully." << endl;
    return true;
}

//----------------------------------------------------------------------------
// Printing
//----------------------------------------------------------------------------

// Prints every course sorted alphanumerically by course number
void printCourseList(const vector<Course>& courses) {
    // Sort pointers so the stored vector keeps its original order
    vector<const Course*> sorted;
    sorted.reserve(courses.size());
    for (const Course& course : courses) {
        sorted.push_back(&course);
    }
    mergeSort(sorted, 0, static_cast<int>(sorted.size()) - 1);

    cout << "Here is a sample schedule:" << endl << endl;
    for (const Course* course : sorted) {
        cout << course->courseNumber << ", " << course->title << endl;
    }
    cout << endl;
}

// Prints one course's number and title, followed by its prerequisite numbers
void printCourse(const vector<Course>& courses, const string& courseNumber) {
    const Course* course = findCourse(courses, courseNumber);
    if (course == nullptr) {
        cout << "Course " << courseNumber << " not found." << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->title << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    // Print prerequisite course numbers on one line, comma-separated
    cout << "Prerequisites: ";
    for (size_t i = 0; i < course->prerequisites.size(); ++i) {
        if (i > 0) {
            cout << ", ";
        }
        cout << course->prerequisites[i];
    }
    cout << endl;
}

// Displays the main menu
void displayMenu() {
    cout << endl;
    cout << "  1. Load Data Structure." << endl;
    cout << "  2. Print Course List." << endl;
    cout << "  3. Print Course." << endl;
    cout << "  9. Exit" << endl << endl;
    cout << "What would you like to do? ";
}

//----------------------------------------------------------------------------
// Main program loop
//----------------------------------------------------------------------------

int main() {
    vector<Course> courses;  // chosen data structure from Project One
    string input;

    cout << "Welcome to the course planner." << endl;

    while (true) {
        displayMenu();

        // Read the whole line so non-numeric input can't break the stream
        if (!getline(cin, input)) {
            break;  // end of input
        }
        input = trim(input);

        if (input == "1") {
            cout << "Enter the course data file name: ";
            string fileName;
            getline(cin, fileName);
            fileName = trim(fileName);
            if (fileName.empty()) {
                cout << "Error: file name cannot be empty." << endl;
            } else {
                loadCourses(fileName, courses);
            }
        } else if (input == "2") {
            if (courses.empty()) {
                cout << "Please load the data structure first (option 1)." << endl;
            } else {
                printCourseList(courses);
            }
        } else if (input == "3") {
            if (courses.empty()) {
                cout << "Please load the data structure first (option 1)." << endl;
            } else {
                cout << "What course do you want to know about? ";
                string courseNumber;
                getline(cin, courseNumber);
                courseNumber = toUpper(trim(courseNumber));
                if (courseNumber.empty()) {
                    cout << "Error: course number cannot be empty." << endl;
                } else {
                    printCourse(courses, courseNumber);
                }
            }
        } else if (input == "9") {
            break;
        } else {
            cout << input << " is not a valid option." << endl;
        }
    }

    cout << "Thank you for using the course planner!" << endl;
    return 0;
}
