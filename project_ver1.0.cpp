#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <stack>
#include <list>
#include <string>
#include <algorithm>

using namespace std;

/* =========================================================
   STRUCTURES & CLASSES
   ========================================================= */

struct Course {
    string courseID;
    string courseName;
    int capacity;
    list<string> enrolledStudents;
    queue<string> waitlist;
    vector<string> prerequisites;
};

struct Student {
    string studentID;
    string studentName;
    list<string> enrolledCourses;
};

struct UndoAction {
    string actionType;
    string studentID;
    string courseID;
};

/* =========================================================
   GLOBAL DATA STRUCTURES
   ========================================================= */

// Hash Tables
unordered_map<string, Student> studentTable;
unordered_map<string, Course> courseTable;

// Graph for prerequisites
unordered_map<string, vector<string>> prerequisiteGraph;

// Stack for undo feature
stack<UndoAction> undoStack;

/* =========================================================
   UTILITY FUNCTIONS
   ========================================================= */

bool studentExists(const string& id) {
    return studentTable.find(id) != studentTable.end();
}

bool courseExists(const string& id) {
    return courseTable.find(id) != courseTable.end();
}

void pressEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

/* =========================================================
   STUDENT MANAGEMENT
   ========================================================= */

void addStudent() {
    Student s;
    cout << "\nEnter Student ID: ";
    cin >> s.studentID;

    if (studentExists(s.studentID)) {
        cout << "Student already exists!\n";
        return;
    }

    cout << "Enter Student Name: ";
    cin.ignore();
    getline(cin, s.studentName);

    studentTable[s.studentID] = s;
    cout << "Student added successfully.\n";
}

void displayStudents() {
    cout << "\n--- STUDENT LIST ---\n";
    for (auto& pair : studentTable) {
        Student& s = pair.second;
        cout << "ID: " << s.studentID
             << " | Name: " << s.studentName << "\nCourses: ";

        for (string c : s.enrolledCourses)
            cout << c << " ";

        cout << "\n-------------------------\n";
    }
}

/* =========================================================
   COURSE MANAGEMENT
   ========================================================= */

void addCourse() {
    Course c;
    cout << "\nEnter Course ID: ";
    cin >> c.courseID;

    if (courseExists(c.courseID)) {
        cout << "Course already exists!\n";
        return;
    }

    cout << "Enter Course Name: ";
    cin.ignore();
    getline(cin, c.courseName);

    cout << "Enter Course Capacity: ";
    cin >> c.capacity;

    int preCount;
    cout << "Enter number of prerequisites: ";
    cin >> preCount;

    for (int i = 0; i < preCount; i++) {
        string pre;
        cout << "Enter prerequisite course ID: ";
        cin >> pre;
        c.prerequisites.push_back(pre);
        prerequisiteGraph[c.courseID].push_back(pre);
    }

    courseTable[c.courseID] = c;
    cout << "Course added successfully.\n";
}

void displayCourses() {
    cout << "\n--- COURSE LIST ---\n";
    for (auto& pair : courseTable) {
        Course& c = pair.second;
        cout << "ID: " << c.courseID
             << " | Name: " << c.courseName
             << " | Capacity: " << c.capacity << "\n";
    }
}

/* =========================================================
   PREREQUISITE CHECK (GRAPH)
   ========================================================= */

bool checkPrerequisites(const string& sid, const string& cid) {
    for (string pre : courseTable[cid].prerequisites) {
        auto& enrolled = studentTable[sid].enrolledCourses;
        if (find(enrolled.begin(), enrolled.end(), pre) == enrolled.end()) {
            return false;
        }
    }
    return true;
}

/* =========================================================
   ENROLLMENT SYSTEM
   ========================================================= */

void enrollStudentInCourse() {
    string sid, cid;
    cout << "\nEnter Student ID: ";
    cin >> sid;
    cout << "Enter Course ID: ";
    cin >> cid;

    if (!studentExists(sid) || !courseExists(cid)) {
        cout << "Invalid Student or Course ID.\n";
        return;
    }

    if (!checkPrerequisites(sid, cid)) {
        cout << "Prerequisites not fulfilled.\n";
        return;
    }

    Course& c = courseTable[cid];
    Student& s = studentTable[sid];

    if (c.capacity > 0) {
        c.capacity--;
        c.enrolledStudents.push_back(sid);
        s.enrolledCourses.push_back(cid);

        undoStack.push({"ENROLL", sid, cid});
        cout << "Student enrolled successfully.\n";
    } else {
        c.waitlist.push(sid);
        cout << "Course full. Student added to waitlist.\n";
    }
}

void dropCourse() {
    string sid, cid;
    cout << "\nEnter Student ID: ";
    cin >> sid;
    cout << "Enter Course ID: ";
    cin >> cid;

    if (!studentExists(sid) || !courseExists(cid)) {
        cout << "Invalid input.\n";
        return;
    }

    Student& s = studentTable[sid];
    Course& c = courseTable[cid];

    s.enrolledCourses.remove(cid);
    c.enrolledStudents.remove(sid);
    c.capacity++;

    if (!c.waitlist.empty()) {
        string nextStudent = c.waitlist.front();
        c.waitlist.pop();

        studentTable[nextStudent].enrolledCourses.push_back(cid);
        c.enrolledStudents.push_back(nextStudent);
        c.capacity--;
    }

    undoStack.push({"DROP", sid, cid});
    cout << "Course dropped successfully.\n";
}

/* =========================================================
   UNDO SYSTEM (STACK)
   ========================================================= */

void undoLastAction() {
    if (undoStack.empty()) {
        cout << "No actions to undo.\n";
        return;
    }

    UndoAction last = undoStack.top();
    undoStack.pop();

    if (last.actionType == "ENROLL") {
        studentTable[last.studentID].enrolledCourses.remove(last.courseID);
        courseTable[last.courseID].enrolledStudents.remove(last.studentID);
        courseTable[last.courseID].capacity++;
        cout << "Enrollment undone.\n";
    }
    else if (last.actionType == "DROP") {
        studentTable[last.studentID].enrolledCourses.push_back(last.courseID);
        courseTable[last.courseID].enrolledStudents.push_back(last.studentID);
        courseTable[last.courseID].capacity--;
        cout << "Drop undone.\n";
    }
}

/* =========================================================
   MENU SYSTEM
   ========================================================= */

void menu() {
    cout << "\n=========================================\n";
    cout << " UNIVERSITY COURSE REGISTRATION SYSTEM\n";
    cout << "=========================================\n";
    cout << "1. Add Student\n";
    cout << "2. Add Course\n";
    cout << "3. Enroll Student in Course\n";
    cout << "4. Drop Course\n";
    cout << "5. Undo Last Action\n";
    cout << "6. View Students\n";
    cout << "7. View Courses\n";
    cout << "0. Exit\n";
    cout << "=========================================\n";
    cout << "Enter choice: ";
}

/* =========================================================
   MAIN FUNCTION
   ========================================================= */

int main() {
    int choice;

    do {
        menu();
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: addCourse(); break;
            case 3: enrollStudentInCourse(); break;
            case 4: dropCourse(); break;
            case 5: undoLastAction(); break;
            case 6: displayStudents(); break;
            case 7: displayCourses(); break;
            case 0: cout << "Exiting system...\n"; break;
            default: cout << "Invalid choice.\n";
        }
        pressEnter();

    } while (choice != 0);

    return 0;
}
