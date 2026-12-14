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

public:
    HashTable();
    HashTable(unsigned int size);
    virtual ~HashTable();
    void insertNode(const Course& c);
    void printAll();
    void printAllSorted();
    Course search(string courseNumber);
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
    int ASCIIsval = 0;
    for (char c : courseNumber) {
        ASCIIsval = 31 * ASCIIsval + c;
    }
    return ASCIIsval % tableSize;
}

// Insert course using separate chaining
void HashTable::insertNode(const Course& course) {
    unsigned int tempHashIndex = this->hash(course.courseNumber);
    Node& tempNode = buckets.at(tempHashIndex);

    if (tempNode.key == UINT_MAX) {
        tempNode = Node(course, tempHashIndex);
        return;
    }

    // collision: append to linked list
    Node* currentNode = &tempNode;
    while (currentNode->next != nullptr) {
        currentNode = currentNode->next;
    }
    currentNode->next = new Node(course, tempHashIndex);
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

// Simple text menu
void diplayMenu(int& choice) {
    cout << "\n=== Course Planner ===\n";
    cout << "  1) Load data from CSV\n";
    cout << "  2) Show all courses (hash order)\n";
    cout << "  3) Find a specific course\n";
    cout << "  4) Show all courses\n";
    cout << "  9) Exit\n";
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

// Load data into HashTable from fileName
int loadDataFromFile(string& fileName, HashTable* hashTable) {
    ifstream file(fileName);
    if (!file.is_open()) {
        return -1;
    }

    string currentLine, title, number;
    vector<string> prereqs;
    Course tempCourse;

    while (getline(file, currentLine)) {
        if (currentLine.empty()) continue;

        vector<string> row = parseCSVLine(currentLine);
        if (row.size() < 2) continue;

        number = row[0];
        title = row[1];

        if (row.size() > 2) {
            for (unsigned int i = 2; i < row.size(); ++i) {
                if (!row[i].empty()) {
                    prereqs.push_back(row[i]);
                }
            }
        }

        tempCourse.courseNumber = number;
        tempCourse.courseTitle = title;
        tempCourse.prerequisites = prereqs;

        hashTable->insertNode(tempCourse);
        prereqs.clear();
    }

    file.close();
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
        diplayMenu(choice);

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
