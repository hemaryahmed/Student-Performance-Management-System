# Student Academic Performance Management System

A menu-driven console application written in **C** that stores, processes and analyzes students' marks across multiple courses.

Built as the **CSE103 Mini Project**, using loops, two-dimensional arrays, user-defined functions and pointers.

![Main Menu](screenshots/1-main-menu.png)

## Features

- Enter student ID, name and marks for up to **10 students** and **5 courses**
- Calculate **total**, **average** and **letter grade** for each student
- Show **Pass / Fail** status (pass mark: 40 average)
- Display all students' results in a table
- Class performance summary:
  - Student with the highest and the lowest average
  - Class average in each course
  - Number of students who passed and failed
- Search a student by ID
- Input validation: wrong numbers, letters and duplicate IDs are rejected
- Colored, table-style terminal output

## Grading Criteria

| Average Marks | Grade |
|---------------|-------|
| 80 – 100      | A+    |
| 70 – 79       | A     |
| 60 – 69       | B     |
| 50 – 59       | C     |
| 40 – 49       | D     |
| Below 40      | F     |

## C Concepts Used

| Concept | Where it is used |
|---------|------------------|
| **Loops** | `do-while` for the menu, `for` for input and calculation, `while` in `count_pass_fail()` |
| **2D Array** | `marks[MAX_STUDENTS][MAX_COURSES]` stores the marks of all students (row = student, column = course) |
| **Functions** | A separate function for each task: input, calculation, display, search and analysis |
| **Pointers** | `input_count()`, `calculate_result()`, `find_highest_lowest()`, `count_pass_fail()`, `search_student()` |
| **Strings** | Student names are stored in a 2D character array |
| **switch-case** | Menu options |

## How to Run

You need a C compiler such as **GCC**.

```bash
gcc student_performance.c -o spm
```

Windows:

```bash
spm
```

Linux / macOS:

```bash
./spm
```

> Note: Enter student names without spaces (for example `Rahim` or `Rahim_Uddin`).

## Screenshots

### Entering student information
![Enter Student Data](screenshots/2-enter-student-data.png)

### All students' results
![All Results](screenshots/3-all-results.png)

### Class performance summary
![Class Summary](screenshots/4-class-summary.png)

### Searching a student by ID
![Search Student](screenshots/5-search-student.png)

## Project Structure

```
├── student_performance.c   # Complete source code
├── screenshots/            # Program output screenshots
└── README.md
```

## Author

**Hemary**
