/**
 * StudentManager.h
 * ----------------
 * Declares StudentManager, which owns the in-memory collection of
 * Student records and keeps it synchronized with a text file on disk
 * (add/update/delete all trigger an automatic save).
 *
 * NOTE: findStudent() returns a pointer into the internal vector. That
 * pointer is only valid until the next call that mutates the collection
 * (addStudent/updateStudent/deleteStudent), since those may reallocate
 * the underlying storage. Use it immediately; don't store it long-term.
 */

#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "Student.h"
#include <vector>
#include <string>

class StudentManager {
private:
    std::vector<Student> students;
    std::string filename;

    void loadFromFile();
    int findIndexByRoll(int rollNumber) const;

public:
    explicit StudentManager(const std::string& filename = "students.txt");

    bool saveToFile() const;

    bool addStudent(const Student& s);
    bool updateStudent(int rollNumber, const Student& updatedData);
    bool deleteStudent(int rollNumber);

    void displayAll() const;
    const Student* findStudent(int rollNumber) const;
    bool rollExists(int rollNumber) const;
    int totalStudents() const;
};

#endif // STUDENT_MANAGER_H
