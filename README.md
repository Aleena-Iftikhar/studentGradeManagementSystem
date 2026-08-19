# 🎓 Student Grade Management System

A **console-based Student Gradebook System** built in **C++**, designed to manage student records, calculate grades, and generate results — all using core Data Structures & OOP principles, with persistent binary file storage (no external database required).

---

## ✨ Features

- 🔐 **Login/Authentication System** — File-based user login verification before accessing the system
- ➕ **Add Student Records** — Create new student entries with marks in 5 subjects
- 📋 **View All Records** — Display all stored students in a clean tabular format
- 🔍 **Search Student** — Retrieve a specific student's record by roll number
- ❌ **Delete Record** — Remove a student's record from storage
- 📊 **Automatic Grade Calculation** — Computes percentage and letter grade based on entered marks
- 🗃️ **Persistent Storage** — Uses binary file I/O (`fstream`) to save/load data (`student.dat`) between sessions
- ⚠️ **Exception Handling** — Graceful error handling (`try` / `catch` / `throw`) for file operations
- 📦 **Stack & Queue Implementation** — Roll numbers tracked using custom `Stack` and `Queue` data structures

---

## 🛠️ Tech Stack

| Category | Details |
|---|---|
| Language | C++ |
| Concepts | Object-Oriented Programming, File Handling, Exception Handling |
| Data Structures | Stack, Queue |
| Storage | Binary file (`student.dat`) |
| Interface | Console / Command-line menu-driven |

---

## 📂 Project Structure

```
studentGradeManagementSystem/
├── gradeSystemFile.cpp   # Main source code — all logic (class, menus, file I/O)
├── student.dat            # Binary data file where student records are stored
└── README.md
```

---

## 🚀 Getting Started

### Prerequisites
- A C++ compiler — [MinGW (g++)](https://www.mingw-w64.org/) or any GCC/Clang setup

### Compile & Run

```bash
# 1. Clone the repository
git clone https://github.com/Aleena-Iftikhar/studentGradeManagementSystem.git
cd studentGradeManagementSystem

# 2. Compile the source file
g++ gradeSystemFile.cpp -o gradebook.exe

# 3. Run the program
gradebook.exe
```

> ⚠️ Note: Update any hardcoded file paths in `gradeSystemFile.cpp` (used for login verification) to match your local system before running.

---

## 🖥️ How It Works

1. On launch, the user is prompted to **log in**.
2. After successful login, the **main menu** offers:
   - **Report/Result Menu** — View results and class-wide performance
   - **New Record Menu** — Add, view, search, or delete student records
3. All student data (roll number, name, and marks in 5 subjects) is written to and read from `student.dat` using binary file streams, so records persist across program runs.

