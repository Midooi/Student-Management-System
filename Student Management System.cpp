#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

// Structure to hold student details
struct Student {
    int id;
    string name;
    vector<string> courses;
};

class StudentManagementSystem {
private:
    vector<Student> students;

    // Helper function to find a student index by ID
    int findStudentById(int id) {
        for (size_t i = 0; i < students.size(); i++) {
            if (students[i].id == id) {
                return i;
            }
        }
        return -1;
    }

    // Helper function to find a student index by Name
    int findStudentByName(const string& name) {
        for (size_t i = 0; i < students.size(); i++) {
            if (students[i].name == name) {
                return i;
            }
        }
        return -1;
    }

    // Helper function to clear input buffer
    void clearBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    // 2. Add Student
    void addStudent() {
        cout << "\n--- Add New Student ---\n";
        Student newStudent;

        cout << "Enter Student ID (integer): ";
        if (!(cin >> newStudent.id)) {
            cout << "Invalid input. ID must be a number.\n";
            clearBuffer();
            return;
        }
        clearBuffer();

        if (findStudentById(newStudent.id) != -1) {
            cout << "A student with this ID already exists!\n";
            return;
        }

        cout << "Enter Student Name: ";
        getline(cin, newStudent.name);

        students.push_back(newStudent);
        cout << "Success! Student added to the system.\n";
    }

    // 3. Delete Student
    void deleteStudent() {
        cout << "\n--- Delete Student ---\n";
        if (students.empty()) {
            cout << "No students currently in the system.\n";
            return;
        }

        cout << "Delete by (1) ID or (2) Name? Enter choice: ";
        int choice;
        cin >> choice;
        clearBuffer();

        int index = -1;

        if (choice == 1) {
            int id;
            cout << "Enter Student ID: ";
            cin >> id;
            clearBuffer();
            index = findStudentById(id);
        }
        else if (choice == 2) {
            string name;
            cout << "Enter Student Name: ";
            getline(cin, name);
            index = findStudentByName(name);
        }
        else {
            cout << "Invalid choice.\n";
            return;
        }

        if (index != -1) {
            cout << "Success! Student \"" << students[index].name << "\" deleted.\n";
            students.erase(students.begin() + index);
        }
        else {
            cout << "Student not found in the system.\n";
        }
    }

    // 4. Add Course to Student
    void addCourseToStudent() {
        cout << "\n--- Add Course to Student ---\n";
        if (students.empty()) {
            cout << "No students currently in the system.\n";
            return;
        }

        int id;
        cout << "Enter Student ID: ";
        cin >> id;
        clearBuffer();

        int index = findStudentById(id);
        if (index != -1) {
            string courseName;
            cout << "Enter Course Name to add: ";
            getline(cin, courseName);

            // Check if student already has this course
            auto it = find(students[index].courses.begin(), students[index].courses.end(), courseName);
            if (it == students[index].courses.end()) {
                students[index].courses.push_back(courseName);
                cout << "Success! Course added to " << students[index].name << "'s schedule.\n";
            }
            else {
                cout << "Student is already enrolled in this course.\n";
            }
        }
        else {
            cout << "Student not found.\n";
        }
    }

    // 5. Delete Course from Student
    void deleteCourseFromStudent() {
        cout << "\n--- Delete Course from Student ---\n";
        if (students.empty()) {
            cout << "No students currently in the system.\n";
            return;
        }

        int id;
        cout << "Enter Student ID: ";
        cin >> id;
        clearBuffer();

        int index = findStudentById(id);
        if (index != -1) {
            if (students[index].courses.empty()) {
                cout << "This student is not enrolled in any courses.\n";
                return;
            }

            string courseName;
            cout << "Enter Course Name to remove: ";
            getline(cin, courseName);

            auto it = find(students[index].courses.begin(), students[index].courses.end(), courseName);
            if (it != students[index].courses.end()) {
                students[index].courses.erase(it);
                cout << "Success! Course removed from " << students[index].name << "'s schedule.\n";
            }
            else {
                cout << "Course not found in the student's schedule.\n";
            }
        }
        else {
            cout << "Student not found.\n";
        }
    }

    // 6. Display All Students
    void displayAllStudents() {
        cout << "\n--- All Students ---\n";
        if (students.empty()) {
            cout << "No students currently in the system.\n";
            cout << "--------------------\n";
            return;
        }

        for (const auto& student : students) {
            cout << "ID: " << student.id << " | Name: " << student.name << "\n";
            cout << "Courses: ";
            if (student.courses.empty()) {
                cout << "None";
            }
            else {
                for (size_t i = 0; i < student.courses.size(); i++) {
                    cout << student.courses[i];
                    if (i < student.courses.size() - 1) cout << ", ";
                }
            }
            cout << "\n--------------------\n";
        }
    }
};

int main() {
    StudentManagementSystem sms;
    int choice;

    cout << "Welcome to the Student Management System!\n";

    do {
        cout << "\n===============================\n";
        cout << "            MENU\n";
        cout << "===============================\n";
        cout << "1. Add Student\n";
        cout << "2. Delete Student\n";
        cout << "3. Add Course to Student\n";
        cout << "4. Delete Course from Student\n";
        cout << "5. Display All Students\n";
        cout << "6. Exit\n";
        cout << "===============================\n";
        cout << "Enter your choice (1-6): ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice) {
        case 1:
            sms.addStudent();
            break;
        case 2:
            sms.deleteStudent();
            break;
        case 3:
            sms.addCourseToStudent();
            break;
        case 4:
            sms.deleteCourseFromStudent();
            break;
        case 5:
            sms.displayAllStudents();
            break;
        case 6:
            cout << "\nExiting Student Management System. Goodbye!\n";
            break;
        default:
            cout << "\nInvalid choice. Please enter a number between 1 and 6.\n";
        }
    } while (choice != 6);

    return 0;
}