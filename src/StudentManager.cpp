/**
 * StudentManager.cpp
 * -------------------
 * Implementation of StudentManager: CRUD operations backed by a plain
 * text file, one student record per line.
 */

#include "StudentManager.h"
#include <fstream>
#include <iostream>

StudentManager::StudentManager(const std::string& filename) : filename(filename) {
    loadFromFile();
}

void StudentManager::loadFromFile() {
    students.clear();
    std::ifstream inFile(filename);
    if (!inFile) {
        // No existing data file yet -- that's fine, it will be created
        // automatically the first time we save.
        return;
    }
    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;
        students.push_back(Student::fromFileString(line));
    }
}

bool StudentManager::saveToFile() const {
    std::ofstream outFile(filename, std::ios::trunc);
    if (!outFile) {
        std::cerr << "Error: could not open '" << filename << "' for writing.\n";
        return false;
    }
    for (const auto& s : students) {
        outFile << s.toFileString() << "\n";
    }
    return true;
}

int StudentManager::findIndexByRoll(int rollNumber) const {
    for (std::size_t i = 0; i < students.size(); ++i) {
        if (students[i].getRollNumber() == rollNumber) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool StudentManager::rollExists(int rollNumber) const {
    return findIndexByRoll(rollNumber) != -1;
}

bool StudentManager::addStudent(const Student& s) {
    if (rollExists(s.getRollNumber())) {
        return false;
    }
    students.push_back(s);
    return saveToFile();
}

bool StudentManager::updateStudent(int rollNumber, const Student& updatedData) {
    int idx = findIndexByRoll(rollNumber);
    if (idx == -1) return false;
    students[idx] = updatedData;
    return saveToFile();
}

bool StudentManager::deleteStudent(int rollNumber) {
    int idx = findIndexByRoll(rollNumber);
    if (idx == -1) return false;
    students.erase(students.begin() + idx);
    return saveToFile();
}

const Student* StudentManager::findStudent(int rollNumber) const {
    int idx = findIndexByRoll(rollNumber);
    if (idx == -1) return nullptr;
    return &students[idx];
}

void StudentManager::displayAll() const {
    if (students.empty()) {
        std::cout << "\nNo student records found.\n";
        return;
    }
    std::cout << "\nTotal Students: " << students.size() << "\n\n";
    Student::displayHeader();
    for (const auto& s : students) {
        s.display();
    }
}

int StudentManager::totalStudents() const {
    return static_cast<int>(students.size());
}
