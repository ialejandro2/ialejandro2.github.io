//============================================================================
// Name        : SNHU CS-300 Project Two
// Author      : Isaias Alejandro
// Version     : 1.0
// Copyright   : Copyright � 2023 SNHU COCE
// Description : Module 7
//============================================================================

#include <algorithm>
#include <iostream>
#include <time.h>      
#include <string>
#include <vector>
#include <climits>
#include <fstream>     
#include <sstream>
#include <unordered_map>    

using namespace std;

const unsigned int DEFAULT_SIZE = 10;

struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;

    Course() {}

    // Constructor 
    Course(const string& number, const string& title, const vector<string>& prereqs) {
        courseNumber = number;
        courseTitle = title;
        prerequisites = prereqs;
    }
};

/*
 * HashTable
 */
class HashTable {
private:
    // Node used for separate chaining
    struct Node {
        Course course;
        unsigned int key;
        Node* next;

        Node() {
            key = UINT_MAX;
            next = nullptr;
        }
        Node(Course c) : Node() { course = c; }
        Node(Course c, unsigned int aKey) : Node(c) { key = aKey; }
    };

    vector<Node> buckets;
    unsigned int tableSize = DEFAULT_SIZE;

    unsigned int hash(const string& key);
    vector<Course> getAllCourses(); // collect entries into a vector

    bool detectCycleDFS(
    const string& courseNumber,
    unordered_map<string, int>& visitState
);

public:
    HashTable();
    HashTable(unsigned int size);
    virtual ~HashTable();
    void insertNode(const Course& c);
    void printAll();
    void printAllSorted();
    Course search(string courseNumber);
    void validatePrerequisites();
    void detectCircularPrerequisites();
};

// Constructors
HashTable::HashTable() {
    buckets.resize(DEFAULT_SIZE);
}
HashTable::HashTable(unsigned int newSize) {
    buckets.resize(newSize);
    tableSize = newSize;
}

// Destructor
HashTable::~HashTable() {
    for (unsigned int i = 0; i < tableSize; ++i) {
        Node* currentNode = buckets[i].next;
        while (currentNode != nullptr) {
            Node* toDelete = currentNode;
            currentNode = currentNode->next;
            delete toDelete;
        }
    }
    buckets.clear();
}

unsigned int HashTable::hash(const string& courseNumber) {
    unsigned int hashValue = 0;

    for (unsigned char c : courseNumber) {
        hashValue = 31u * hashValue + c;
    }

    return hashValue % tableSize;
}

// Insert course using separate chaining
// Insert a course or update an existing course
void HashTable::insertNode(const Course& course) {
    unsigned int tempHashIndex = this->hash(course.courseNumber);
    Node& tempNode = buckets.at(tempHashIndex);

    // Empty bucket: insert the first course
    if (tempNode.key == UINT_MAX) {
        tempNode = Node(course, tempHashIndex);
        return;
    }

    // Check whether this course already exists
    Node* currentNode = &tempNode;

    while (currentNode != nullptr) {
        if (currentNode->course.courseNumber == course.courseNumber) {
            // Update the existing course instead of duplicating it
            currentNode->course = course;
            return;
        }

        // If this is the end of the chain, insert a new node
        if (currentNode->next == nullptr) {
            currentNode->next = new Node(course, tempHashIndex);
            return;
        }

        currentNode = currentNode->next;
    }
}

// Print every course in bucket order
void HashTable::printAll() {
    for (unsigned int i = 0; i < tableSize; ++i) {
        Node* currentNode = &buckets.at(i);
        if (currentNode->key == UINT_MAX) continue;

        cout << currentNode->course.courseNumber << " - " << currentNode->course.courseTitle << '\n';

        while (currentNode->next != nullptr) {
            currentNode = currentNode->next;
            cout << currentNode->course.courseNumber << " - " << currentNode->course.courseTitle << '\n';
        }
    }
}

// Gather all courses into a vector
vector<Course> HashTable::getAllCourses() {
    vector<Course> courses;
    for (unsigned int i = 0; i < tableSize; ++i) {
        Node* currentNode = &buckets.at(i);
        if (currentNode->key != UINT_MAX) {
            courses.push_back(currentNode->course);
            while (currentNode->next != nullptr) {
                currentNode = currentNode->next;
                courses.push_back(currentNode->course);
            }
        }
    }
    return courses;
}

// Print courses sorted by courseNumber
void HashTable::printAllSorted() {
    vector<Course> courses = this->getAllCourses();

    sort(courses.begin(), courses.end(),
        [](const Course& course1, const Course& course2) {
            return course1.courseNumber < course2.courseNumber;
        });

    for (const Course& course : courses) {
        cout << course.courseNumber << " - " << course.courseTitle << '\n';
    }
}

// Look up a single course by id
Course HashTable::search(string courseNumber) {
    Course tempCourse;
    unsigned int tempKey = hash(courseNumber);

    Node* tempNode = &buckets.at(tempKey);
    while (tempNode != nullptr) {
        if (tempNode->course.courseNumber == courseNumber) {
            return tempNode->course;
        }
        tempNode = tempNode->next;
    }
    return tempCourse; // not found
}

// Check that all prerequisite courses exist
void HashTable::validatePrerequisites() {
    vector<Course> courses = getAllCourses();
    bool allValid = true;

    cout << "\n=== Missing Prerequisite Check ===\n";
    cout << "Checking that all required courses exist in the catalog...\n";

    for (const Course& course : courses) {
        for (const string& prereq : course.prerequisites) {

            // Check whether the prerequisite exists
            Course found = search(prereq);

            if (found.courseNumber.empty()) {
                cout << "Missing prerequisite: "
                     << prereq << " required by "
                     << course.courseNumber << '\n';

                allValid = false;
            }
        }
    }

    if (allValid) {
        cout << "All prerequisites exist in the course list.\n";
    }
}

// Use Depth-First Search to detect circular prerequisites
bool HashTable::detectCycleDFS(
    const string& courseNumber,
    unordered_map<string, int>& visitState
) {
    // State 1 means this course is already in the current path
    if (visitState[courseNumber] == 1) {
        cout << "Circular prerequisite detected involving: "
             << courseNumber << '\n';
        return true;
    }

    // State 2 means this course has already been checked
    if (visitState[courseNumber] == 2) {
        return false;
    }

    // Mark the course as currently being explored
    visitState[courseNumber] = 1;

    Course course = search(courseNumber);

    // Check each prerequisite recursively
    for (const string& prereq : course.prerequisites) {
        // Skip missing prerequisites; the other validator handles those
        if (search(prereq).courseNumber.empty()) {
            continue;
        }

        if (detectCycleDFS(prereq, visitState)) {
            return true;
        }
    }

    // Finished exploring this course
    visitState[courseNumber] = 2;
    return false;
}

// Check the course catalog for circular prerequisites
void HashTable::detectCircularPrerequisites() {
    vector<Course> courses = getAllCourses();
    unordered_map<string, int> visitState;

    cout << "\n=== Conflicting Course Requirements Check ===\n";
    cout << "Checking for courses that require each other in a cycle...\n";

    for (const Course& course : courses) {
        if (visitState[course.courseNumber] == 0) {
            if (detectCycleDFS(course.courseNumber, visitState)) {
                return;
            }
        }
    }

    cout << "No circular prerequisites detected.\n";
}

// Simple text menu

void displayMenu(int& choice) {
    cout << "\n=== Student Course Planner ===\n";
    cout << " 1) Load course catalog\n";
    cout << " 2) View courses (unsorted)\n";
    cout << " 3) Search for a course\n";
    cout << " 4) View courses (sorted by course number)\n";
    cout << " 5) Check for missing prerequisite courses\n";
    cout << " 6) Check for conflicting course requirements\n";
    cout << " 9) Exit program\n";
    cout << "Select an option: ";
    cin >> choice;
}


// Basic CSV splitter
vector<string> parseCSVLine(const string& line) {
    vector<string> tokens;
    string token;

    for (char c : line) {
        if (c == '\r') continue;
        if (c == ',') {
            tokens.push_back(token);
            token.clear();
        }
        else {
            token += c;
        }
    }
    tokens.push_back(token);
    return tokens;
}

// Load course data from a CSV file with basic validation
int loadDataFromFile(string& fileName, HashTable* hashTable) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: Unable to open file: " << fileName << '\n';
        return -1;
    }

    string currentLine;
    int lineNumber = 0;
    int loadedCourses = 0;
    int invalidRows = 0;

    while (getline(file, currentLine)) {
        ++lineNumber;

        // Skip completely empty lines
        if (currentLine.empty()) {
            continue;
        }

        vector<string> row = parseCSVLine(currentLine);

        // A valid course requires a number and title
        if (row.size() < 2 || row[0].empty() || row[1].empty()) {
            cout << "Invalid course data on line "
                 << lineNumber << ": " << currentLine << '\n';

            ++invalidRows;
            continue;
        }

        // Create a new course for each row
        Course course;
        course.courseNumber = row[0];
        course.courseTitle = row[1];

        // Add prerequisites, if present
        for (unsigned int i = 2; i < row.size(); ++i) {
            if (!row[i].empty()) {
                course.prerequisites.push_back(row[i]);
            }
        }

        hashTable->insertNode(course);
        ++loadedCourses;
    }

    file.close();

    cout << "Courses loaded: " << loadedCourses << '\n';
    cout << "Invalid rows skipped: " << invalidRows << '\n';

    if (loadedCourses == 0) {
        cout << "Error: No valid courses were loaded.\n";
        return -1;
    }

    return 0;
}

void displayCourseInfo(Course course) {
    cout << course.courseNumber << " | " << course.courseTitle << " | ";
    if (!course.prerequisites.empty()) {
        for (unsigned int i = 0; i < course.prerequisites.size(); ++i) {
            cout << course.prerequisites.at(i);
            if (i + 1 < course.prerequisites.size()) cout << ", ";
        }
    }
    else {
        cout << "No prerequisites";
    }
    cout << "\n\n";
}

int main() {
    bool dataIsLoaded = false;
    clock_t ticks;

    HashTable* hashtable = new HashTable();
    Course tempCourse;

    string file = "";
    cout << "Enter CSV file name to load: ";
    cin >> file;

    int choice = 0;
    string courseNumber = "";

    while (choice != 9) {
        displayMenu(choice);

        switch (choice) {
        case 1:
            if (loadDataFromFile(file, hashtable) == 0) {
                cout << "Data load: OK\n";
                dataIsLoaded = true;
            }
            else {
                cout << "Data load: FAILED (check file name/path)\n";
            }
            break;

        case 2:
            if (dataIsLoaded) {
                ticks = clock();
                hashtable->printAll();
                ticks = clock() - ticks;
                cout << "time: " << ticks << " clock ticks\n";
                cout << "time: " << (ticks * 1.0 / CLOCKS_PER_SEC) << " seconds\n";
            }
            else {
                cout << "Please load data first.\n";
            }
            break;

        case 3:
            if (dataIsLoaded) {
                cout << "Course to search (e.g., CS101): ";
                cin >> courseNumber;

                ticks = clock();
                Course course = hashtable->search(courseNumber);
                ticks = clock() - ticks;

                if (course.courseNumber == courseNumber) {
                    displayCourseInfo(course);
                }
                else {
                    cout << "No match for \"" << courseNumber << "\"\n\n";
                }

                cout << "time: " << ticks << " clock ticks\n";
                cout << "time: " << (ticks * 1.0 / CLOCKS_PER_SEC) << " seconds\n";
            }
            else {
                cout << "Please load data first.\n";
            }
            break;

        case 4:
            if (dataIsLoaded) {
                ticks = clock();
                hashtable->printAllSorted();
                ticks = clock() - ticks;
                cout << "time: " << ticks << " clock ticks\n";
                cout << "time: " << (ticks * 1.0 / CLOCKS_PER_SEC) << " seconds\n";
            }
            else {
                cout << "Please load data first.\n";
            }
            break;

        case 5:
            if (dataIsLoaded) {
                hashtable->validatePrerequisites();
            }
            else {
                cout << "Please load data first.\n";
            }
             break;

        case 6:
            if (dataIsLoaded) {
                 hashtable->detectCircularPrerequisites();
            }
            else {
                cout << "Please load data first.\n";
            }
            break;

        case 9:
            break;

        default:
            cout << choice << " is not a recognized option.\n\n";
            break;
        }
    }

    cout << "Thanks for using the planner. Goodbye!\n";
    delete hashtable;
    return 0;
}
