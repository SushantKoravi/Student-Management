/**
 * Student.cpp
 * -----------
 * Implementation of the Student class.
 */

#include "Student.h"
#include <sstream>
#include <iostream>
#include <iomanip>
#include <vector>

Student::Student()
    : rollNumber(0), name(""), age(0), course(""), marks(0.0), email(""), phone("") {}

Student::Student(int rollNumber, const std::string& name, int age,
                  const std::string& course, double marks,
                  const std::string& email, const std::string& phone)
    : rollNumber(rollNumber), name(name), age(age), course(course),
      marks(marks), email(email), phone(phone) {}

int Student::getRollNumber() const { return rollNumber; }
const std::string& Student::getName() const { return name; }
int Student::getAge() const { return age; }
const std::string& Student::getCourse() const { return course; }
double Student::getMarks() const { return marks; }
const std::string& Student::getEmail() const { return email; }
const std::string& Student::getPhone() const { return phone; }

void Student::setRollNumber(int r) { rollNumber = r; }
void Student::setName(const std::string& n) { name = n; }
void Student::setAge(int a) { age = a; }
void Student::setCourse(const std::string& c) { course = c; }
void Student::setMarks(double m) { marks = m; }
void Student::setEmail(const std::string& e) { email = e; }
void Student::setPhone(const std::string& p) { phone = p; }

std::string Student::getGrade() const {
    if (marks >= 90) return "A+";
    if (marks >= 80) return "A";
    if (marks >= 70) return "B";
    if (marks >= 60) return "C";
    if (marks >= 50) return "D";
    return "F";
}

std::string Student::toFileString() const {
    std::ostringstream oss;
    oss << rollNumber << '|' << name << '|' << age << '|' << course << '|'
        << marks << '|' << email << '|' << phone;
    return oss.str();
}

Student Student::fromFileString(const std::string& line) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, '|')) {
        tokens.push_back(token);
    }
    // A trailing empty field won't produce a token via getline, so pad it.
    while (tokens.size() < 7) tokens.push_back("");

    Student s;
    try { s.rollNumber = std::stoi(tokens[0]); } catch (...) { s.rollNumber = 0; }
    s.name = tokens[1];
    try { s.age = std::stoi(tokens[2]); } catch (...) { s.age = 0; }
    s.course = tokens[3];
    try { s.marks = std::stod(tokens[4]); } catch (...) { s.marks = 0.0; }
    s.email = tokens[5];
    s.phone = tokens[6];
    return s;
}

namespace {
    // Shortens a field to fit its column, appending "..." when truncated,
    // so a long name/course/email can't throw off the table alignment.
    std::string truncate(const std::string& s, std::size_t maxLen) {
        if (s.length() <= maxLen) return s;
        if (maxLen <= 3) return s.substr(0, maxLen);
        return s.substr(0, maxLen - 3) + "...";
    }
}

void Student::displayHeader() {
    std::cout << std::left
              << std::setw(8)  << "Roll"
              << std::setw(22) << "Name"
              << std::setw(5)  << "Age"
              << std::setw(20) << "Course"
              << std::setw(8)  << "Marks"
              << std::setw(7)  << "Grade"
              << std::setw(24) << "Email"
              << std::setw(14) << "Phone"
              << "\n";
    std::cout << std::string(108, '-') << "\n";
}

void Student::display() const {
    std::cout << std::left
              << std::setw(8)  << rollNumber
              << std::setw(22) << truncate(name, 21)
              << std::setw(5)  << age
              << std::setw(20) << truncate(course, 19)
              << std::setw(8)  << std::fixed << std::setprecision(2) << marks
              << std::setw(7)  << getGrade()
              << std::setw(24) << truncate(email, 23)
              << std::setw(14) << truncate(phone, 13)
              << "\n";
}
