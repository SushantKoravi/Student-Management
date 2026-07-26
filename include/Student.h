/**
 * Student.h
 * ---------
 * Declares the Student class: a simple data model representing one
 * student record (roll number, name, age, course, marks, email, phone).
 *
 * The class also knows how to serialize/deserialize itself to a single
 * '|'-delimited line of text, which is how StudentManager persists
 * records to disk.
 */

#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
private:
    int rollNumber;
    std::string name;
    int age;
    std::string course;
    double marks;
    std::string email;
    std::string phone;

public:
    Student();
    Student(int rollNumber, const std::string& name, int age,
            const std::string& course, double marks,
            const std::string& email, const std::string& phone);

    // Getters
    int getRollNumber() const;
    const std::string& getName() const;
    int getAge() const;
    const std::string& getCourse() const;
    double getMarks() const;
    const std::string& getEmail() const;
    const std::string& getPhone() const;

    // Setters
    void setRollNumber(int r);
    void setName(const std::string& n);
    void setAge(int a);
    void setCourse(const std::string& c);
    void setMarks(double m);
    void setEmail(const std::string& e);
    void setPhone(const std::string& p);

    // Returns a letter grade computed from marks.
    std::string getGrade() const;

    // Serialization for file storage: "roll|name|age|course|marks|email|phone"
    std::string toFileString() const;
    static Student fromFileString(const std::string& line);

    // Console output helpers.
    void display() const;
    static void displayHeader();
};

#endif // STUDENT_H
