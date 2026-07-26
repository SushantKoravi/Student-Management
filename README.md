# Student Management System (C++)

A console-based Student Management System that lets you add, update, delete,
search, and display student records, with data persisted to disk using file
handling — no database required.

## Features

- Add new student records (with duplicate roll-number protection)
- View all student records in a neatly formatted table
- Search for a student by roll number
- Update an existing student's details
- Delete a student record (with a confirmation prompt)
- Automatic letter-grade calculation from marks
- Data persists across runs in a plain text file (`students.txt`)
- Input validation everywhere: numeric ranges, empty fields, malformed input

## Project Structure

```
StudentManagementSystem/
├── include/
│   ├── Student.h            # Student class declaration
│   └── StudentManager.h     # StudentManager class declaration (CRUD + file I/O)
├── src/
│   ├── Student.cpp          # Student class implementation
│   ├── StudentManager.cpp   # StudentManager class implementation
│   └── main.cpp             # Menu-driven console interface
├── Makefile
├── .gitignore
└── README.md
```

The code is split into three layers on purpose: `Student` represents a single
record, `StudentManager` owns the collection and the file I/O, and `main.cpp`
handles the menu and user input. This keeps each piece easy to read, test, and
extend on its own.

## Requirements

A C++17-compatible compiler — g++, clang++, or MSVC.

## How to Compile & Run

### Option 1: using `make` (Linux/macOS, or Windows with MinGW)
```bash
make
./student_management_system
```

### Option 2: compiling manually
```bash
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o student_management_system
./student_management_system
```
On Windows, run the same command from a MinGW/MSYS2 terminal, then launch
`student_management_system.exe`.

## Usage

```
============================================
       STUDENT MANAGEMENT SYSTEM
============================================
 1. Add Student
 2. View All Students
 3. Search Student (by Roll No.)
 4. Update Student
 5. Delete Student
 6. Exit
============================================
```
Enter a number 1-6 and follow the prompts.

By default, records are stored in `students.txt` next to the executable. You
can point the program at a different data file by passing it as a command-line
argument, which is handy for keeping separate class rosters:
```bash
./student_management_system section_a.txt
```

## Data File Format

Each line in `students.txt` is one student record, with fields separated by `|`:
```
RollNumber|Name|Age|Course|Marks|Email|Phone
```
Example:
```
101|Alice Johnson|20|Computer Science|88.50|alice@example.com|9876543210
```
It's plain text, so it can be opened, backed up, or inspected in any editor —
no special tooling needed.

## Notes

- Roll numbers must be unique; the system blocks duplicate entries.
- The `|` character can't be used in name/course/email/phone fields since
  it's the field separator.
- Grades are computed automatically from marks: A+ (90+), A (80-89),
  B (70-79), C (60-69), D (50-59), F (below 50).
- `run make clean` removes the compiled binary, object files, and the data
  file — useful for resetting to a clean slate.

## Possible Enhancements

- Sort/filter by name, course, or marks
- Export to CSV for spreadsheets
- Switch storage to a binary file or SQLite for larger datasets
- A GUI front end (Qt, wxWidgets, etc.)
