/**
 * main.cpp
 * --------
 * Menu-driven console interface for the Student Management System.
 * All input validation lives here; StudentManager stays focused on
 * data + file handling, Student stays focused on representing a record.
 *
 * Usage:
 *   ./student_management_system            (uses students.txt)
 *   ./student_management_system data.txt   (uses a custom data file)
 */

#include <iostream>
#include <limits>
#include <string>
#include "Student.h"
#include "StudentManager.h"

// ---------------------------------------------------------------------
// Input helpers
// ---------------------------------------------------------------------

void clearInputStream() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int getValidatedInt(const std::string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            clearInputStream();
            return value;
        }
        clearInputStream();
        std::cout << "Invalid input. Please enter a whole number between "
                  << minVal << " and " << maxVal << ".\n";
    }
}

double getValidatedDouble(const std::string& prompt, double minVal, double maxVal) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            clearInputStream();
            return value;
        }
        clearInputStream();
        std::cout << "Invalid input. Please enter a number between "
                  << minVal << " and " << maxVal << ".\n";
    }
}

std::string getValidatedString(const std::string& prompt, bool allowEmpty = false) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (value.find('|') != std::string::npos) {
            std::cout << "Invalid input: the '|' character is reserved and not allowed.\n";
            continue;
        }
        if (!allowEmpty && value.empty()) {
            std::cout << "This field cannot be empty.\n";
            continue;
        }
        return value;
    }
}

// ---------------------------------------------------------------------
// Menu actions
// ---------------------------------------------------------------------

void printMenu() {
    std::cout << "\n============================================\n";
    std::cout << "       STUDENT MANAGEMENT SYSTEM\n";
    std::cout << "============================================\n";
    std::cout << " 1. Add Student\n";
    std::cout << " 2. View All Students\n";
    std::cout << " 3. Search Student (by Roll No.)\n";
    std::cout << " 4. Update Student\n";
    std::cout << " 5. Delete Student\n";
    std::cout << " 6. Exit\n";
    std::cout << "============================================\n";
}

void handleAdd(StudentManager& manager) {
    std::cout << "\n--- Add New Student ---\n";
    int roll = getValidatedInt("Enter Roll Number: ", 1, 999999999);

    if (manager.rollExists(roll)) {
        std::cout << "A student with Roll Number " << roll << " already exists.\n";
        return;
    }

    std::string name = getValidatedString("Enter Name: ");
    int age = getValidatedInt("Enter Age: ", 1, 120);
    std::string course = getValidatedString("Enter Course: ");
    double marks = getValidatedDouble("Enter Marks (0-100): ", 0, 100);
    std::string email = getValidatedString("Enter Email (optional): ", true);
    std::string phone = getValidatedString("Enter Phone (optional): ", true);

    Student s(roll, name, age, course, marks, email, phone);
    if (manager.addStudent(s)) {
        std::cout << "Student added successfully!\n";
    } else {
        std::cout << "Failed to add student.\n";
    }
}

void handleDisplay(StudentManager& manager) {
    std::cout << "\n--- All Students ---\n";
    manager.displayAll();
}

void handleSearch(StudentManager& manager) {
    std::cout << "\n--- Search Student ---\n";
    int roll = getValidatedInt("Enter Roll Number to search: ", 1, 999999999);
    const Student* s = manager.findStudent(roll);
    if (s == nullptr) {
        std::cout << "No student found with Roll Number " << roll << ".\n";
        return;
    }
    std::cout << "\n";
    Student::displayHeader();
    s->display();
}

void handleUpdate(StudentManager& manager) {
    std::cout << "\n--- Update Student ---\n";
    int roll = getValidatedInt("Enter Roll Number to update: ", 1, 999999999);
    const Student* existing = manager.findStudent(roll);
    if (existing == nullptr) {
        std::cout << "No student found with Roll Number " << roll << ".\n";
        return;
    }

    std::cout << "Current details:\n";
    Student::displayHeader();
    existing->display();

    std::cout << "\nEnter new details (Roll Number stays the same):\n";
    std::string name = getValidatedString("Enter Name: ");
    int age = getValidatedInt("Enter Age: ", 1, 120);
    std::string course = getValidatedString("Enter Course: ");
    double marks = getValidatedDouble("Enter Marks (0-100): ", 0, 100);
    std::string email = getValidatedString("Enter Email (optional): ", true);
    std::string phone = getValidatedString("Enter Phone (optional): ", true);

    Student updated(roll, name, age, course, marks, email, phone);
    if (manager.updateStudent(roll, updated)) {
        std::cout << "Student updated successfully!\n";
    } else {
        std::cout << "Failed to update student.\n";
    }
}

void handleDelete(StudentManager& manager) {
    std::cout << "\n--- Delete Student ---\n";
    int roll = getValidatedInt("Enter Roll Number to delete: ", 1, 999999999);
    const Student* existing = manager.findStudent(roll);
    if (existing == nullptr) {
        std::cout << "No student found with Roll Number " << roll << ".\n";
        return;
    }

    std::cout << "Record to be deleted:\n";
    Student::displayHeader();
    existing->display();

    std::cout << "Are you sure you want to delete this record? (y/n): ";
    char confirm;
    std::cin >> confirm;
    clearInputStream();

    if (confirm == 'y' || confirm == 'Y') {
        if (manager.deleteStudent(roll)) {
            std::cout << "Student deleted successfully!\n";
        } else {
            std::cout << "Failed to delete student.\n";
        }
    } else {
        std::cout << "Delete cancelled.\n";
    }
}

// ---------------------------------------------------------------------
// main
// ---------------------------------------------------------------------

int main(int argc, char* argv[]) {
    std::string dataFile = "students.txt";
    if (argc > 1) {
        dataFile = argv[1];
    }

    StudentManager manager(dataFile);
    std::cout << "Welcome to the Student Management System\n";
    std::cout << "(Data file: " << dataFile << ")\n";

    bool running = true;
    while (running) {
        printMenu();
        int choice = getValidatedInt("Enter your choice (1-6): ", 1, 6);

        switch (choice) {
            case 1: handleAdd(manager);     break;
            case 2: handleDisplay(manager); break;
            case 3: handleSearch(manager);  break;
            case 4: handleUpdate(manager);  break;
            case 5: handleDelete(manager);  break;
            case 6:
                std::cout << "\nThank you for using the Student Management System. Goodbye!\n";
                running = false;
                break;
        }
    }

    return 0;
}
