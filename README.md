# 🎓 University Course Registration System

### 📚 Data Structures & Algorithms — Semester Project

A C++ based **University Course Registration System** designed to simplify student registration, course management, enrollment, prerequisite verification, timetable scheduling, and academic record management.

This project demonstrates the practical implementation of fundamental **Data Structures and Algorithms (DSA)** using C++.

<p align="center">
  <img src="https://img.shields.io/badge/Language-C++17-blue?style=for-the-badge&logo=c%2B%2B" alt="C++17">
  <img src="https://img.shields.io/badge/Project-DSA-orange?style=for-the-badge" alt="DSA Project">
  <img src="https://img.shields.io/badge/Platform-Windows-lightgrey?style=for-the-badge&logo=windows" alt="Windows">
  <img src="https://img.shields.io/badge/Status-In%20Development-yellow?style=for-the-badge" alt="In Development">
</p>

---

## 📌 Project Overview

The University Course Registration System provides a structured platform for students and administrators to manage university course registration activities.

Students can register accounts, explore available courses, enroll in courses, drop courses, and maintain their academic records.

Administrators can manage the course catalog, update course information, monitor enrollment, and generate reports.

The main objective is to implement core DSA concepts through a practical, menu-driven C++ application.

## 🎯 Project Objectives

- Implement fundamental data structures using C++.
- Develop an efficient student registration and login system.
- Organize and manage university courses.
- Implement course enrollment and dropping functionality.
- Verify course prerequisites using graphs.
- Manage waiting lists using queues.
- Detect timetable clashes using sorting algorithms.
- Store and retrieve records using file handling.
- Understand and analyze algorithmic time complexity.

---

## 🚀 Main Features

The project consists of eight major modules.

| # | Feature | Description | Data Structure |
|---|---|---|---|
| 1 | 👨‍🎓 Student Registration & Login | Student account creation, login and duplicate ID verification. | Hash Table |
| 2 | 📚 Course Catalog | Add, search and display university courses. | Binary Search Tree |
| 3 | 📝 Course Enrollment & Drop | Enroll in and drop courses with validation. | Linked List + BST |
| 4 | 🔗 Prerequisite Verification | Verify course prerequisites and detect cycles. | Directed Graph + DFS |
| 5 | ⏳ Waiting List Management | Manage students waiting for available seats. | Linked Queue |
| 6 | 🗓️ Timetable & Clash Detection | Generate timetables and identify overlapping classes. | Array + Merge Sort |
| 7 | 📊 Student Academic Records | Maintain registered and completed course records. | Linked Lists |
| 8 | 🛠️ Admin & Course Management | Manage courses and generate enrollment reports. | BST + Graph |

---

## 🧠 Data Structures & Algorithms

This project focuses on implementing data structures and algorithms to solve real-world registration problems.

### 1. #️⃣ Hash Table

**Used in:** Student Registration & Login

- Store student records using unique student IDs.
- Perform efficient student searching.
- Prevent duplicate student registration.
- Handle collisions using Separate Chaining.

**Average Time Complexity:** `O(1)`

### 2. 🌳 Binary Search Tree (BST)

**Used in:** Course Catalog & Admin Management

- Insert new courses.
- Search courses using course codes.
- Update and delete course records.
- Display courses in sorted order using In-order Traversal.

**Average Search Complexity:** `O(log n)` for a balanced tree.

### 3. 🔗 Linked List

**Used in:** Course Enrollment & Academic Records

- Maintain registered courses.
- Store completed courses.
- Insert and delete course records dynamically.
- Search student course records.

**Insertion at Head:** `O(1)`

### 4. 🕸️ Graph

**Used in:** Prerequisite Verification

- Represent relationships between courses.
- Maintain prerequisite dependencies.
- Implement Depth-First Search (DFS).
- Detect cycles in prerequisite relationships.
- Generate topological ordering.

**DFS Complexity:** `O(V + E)`

### 5. ⏳ Queue

**Used in:** Waiting List Management

- Maintain students waiting for available seats.
- Follow First-In-First-Out (FIFO).
- Enqueue students when a course is full.
- Dequeue eligible students when seats become available.

**Enqueue / Dequeue:** `O(1)`

### 6. 🔀 Merge Sort

**Used in:** Timetable Management

- Sort class schedules by day and starting time.
- Organize timetable records.
- Support efficient timetable clash detection.

**Time Complexity:** `O(n log n)`

### 7. ⏰ Interval Overlap Detection

**Used in:** Timetable Clash Detection

The system checks whether two classes overlap.

```cpp
a.start < b.end && b.start < a.end
```

Back-to-back classes are allowed if one class ends exactly when another begins.

---

## 🔄 Course Enrollment Workflow

The enrollment process follows a sequence of validation checks.

```text
          👨‍🎓 Student Selects Course
                     |
                     v
             📚 Course Exists?
                     |
                     v
            🔎 Already Enrolled?
                     |
                     v
         🔗 Prerequisites Completed?
                     |
                     v
           🎓 Credit Limit Valid?
                     |
                     v
           🗓️ Timetable Clash?
                     |
                     v
             💺 Seat Available?
                     |
             +-------+-------+
             |               |
            YES              NO
             |               |
             v               v
       ✅ Enroll Student   ⏳ Add to Queue
             |               |
             +-------+-------+
                     |
                     v
               💾 Save Data
```

### Enrollment Validation

Before confirming enrollment, the system checks:

1. Course availability.
2. Duplicate enrollment.
3. Prerequisite completion.
4. Maximum credit limit.
5. Timetable conflicts.
6. Available course seats.

If all conditions are satisfied, the student is enrolled successfully.

If the course is full, the student can join the waiting list.

---

## 🏗️ Project Architecture

The application follows a modular architecture with three major layers.

| Layer | Responsibility |
|---|---|
| 📦 Models | Student, Course and TimeSlot structures. |
| 🧠 Data Structures | Hash Table, BST, Linked List, Queue and Graph implementations. |
| ⚙️ Logic & UI | Registration rules, menus, file handling and application operations. |

### 📁 Project Directory Structure

```text
course-registration/
│
├── include/
│   ├── models.h
│   ├── HashTable.h
│   ├── CourseBST.h
│   ├── LinkedList.h
│   ├── Queue.h
│   ├── Graph.h
│   └── Sort.h
│
├── src/
│   ├── main.cpp
│   ├── Menu.cpp
│   ├── Registrar.cpp
│   └── FileManager.cpp
│
├── data/
│   ├── students.csv
│   ├── courses.csv
│   ├── prereqs.csv
│   ├── enrollments.csv
│   ├── completed.csv
│   └── waitlists.csv
│
├── README.md
│
└── .gitignore
```

---

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| 💻 C++ | Core programming language |
| ⚙️ C++17 | Programming standard |
| 🧠 DSA | Data structures and algorithms |
| 📂 CSV | Data storage and file handling |
| 🔧 Git | Version control |
| 🐙 GitHub | Source code management |
| 🖥️ GCC / MinGW | Compilation |

---

## ⚙️ Installation & Setup

### 📋 Requirements

- Windows / Linux / macOS
- GCC or MinGW C++ compiler
- C++17 support
- Git

### 1. Clone Repository

```bash
git clone <repository-url>
```

### 2. Navigate to Project Directory

```bash
cd course-registration
```

### 3. Compile the Project

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o registration
```

### 4. Run the Application

**Windows:**

```bash
registration.exe
```

**Linux / macOS:**

```bash
./registration
```

---

## 💾 File Handling & Data Storage

The system uses CSV files to maintain persistent records.

| File | Purpose |
|---|---|
| `students.csv` | Student information |
| `courses.csv` | Course information |
| `prereqs.csv` | Course prerequisites |
| `enrollments.csv` | Student enrollment records |
| `completed.csv` | Completed courses |
| `waitlists.csv` | Waiting list records |

The application loads available records at startup and saves changes to the relevant files.

---

## ⏱️ Time Complexity Analysis

| Operation | Data Structure | Time Complexity |
|---|---|---|
| Find Student | Hash Table | `O(1)` Average |
| Find Course | BST | `O(log n)` Balanced |
| Display Sorted Courses | BST In-order | `O(n)` |
| Insert Course in Student List | Linked List | `O(1)` |
| Search Registered Courses | Linked List | `O(n)` |
| Enqueue Student | Queue | `O(1)` |
| Dequeue Student | Queue | `O(1)` |
| Prerequisite Cycle Detection | DFS | `O(V + E)` |
| Timetable Sorting | Merge Sort | `O(n log n)` |
| Timetable Clash Scanning | Interval Scan | `O(n)` |

*Note: BST operations can reach O(n) in the worst case if the tree becomes unbalanced.*

---

## 🧪 Testing & Validation

The following scenarios will be tested to ensure reliable system functionality.

- [ ] 👨‍🎓 Student registration
- [ ] 🔐 Student login authentication
- [ ] 🚫 Duplicate student ID prevention
- [ ] 📚 Course insertion and searching
- [ ] 🌳 BST deletion operations
- [ ] 📝 Course enrollment and dropping
- [ ] 🔗 Prerequisite verification
- [ ] 🔄 Graph cycle detection
- [ ] ⏳ Waiting list FIFO verification
- [ ] 🗓️ Timetable clash detection
- [ ] 📊 Academic record management
- [ ] 💾 CSV data persistence
- [ ] 🧹 Dynamic memory management

---

## 🌿 Git & GitHub Workflow

The project follows a structured Git branching strategy.

| Branch | Purpose |
|---|---|
| `main` | Stable project version |
| `develop` | Integration of completed features |
| `feature/student-auth` | Student registration and login |
| `feature/course-catalog` | Course catalog |
| `feature/enroll-drop` | Course enrollment |
| `feature/prerequisites` | Prerequisite verification |
| `feature/waitlist` | Waiting list |
| `feature/timetable` | Timetable management |
| `feature/admin-courses` | Admin course management |

### Example Git Commands

```bash
git checkout develop

git checkout -b feature/course-catalog

git add .

git commit -m "Add course catalog functionality"

git push -u origin feature/course-catalog
```

---

## 🔮 Future Improvements

Possible improvements for future versions:

- 📈 Self-balancing AVL Tree implementation.
- 🔐 Improved password security.
- 📊 Advanced academic reports.
- 🗓️ Improved timetable management.
- ⚡ Performance optimization.
- 🖥️ Graphical User Interface (GUI), if permitted by project scope.

---

## 🎓 Academic Information

| Detail | Information |
|---|---|
| 📚 Project Title | University Course Registration System |
| 📖 Course | CS-221: Data Structures & Algorithms |
| 💻 Language | C++ |
| 🏫 Project Type | Semester Project |
| 👨‍🎓 Student Name | Your Name |
| 🆔 Registration Number | Your Registration Number |
| 🏛️ Department | Your Department |
| 👨‍🏫 Instructor | Instructor Name |

---

## ⭐ Acknowledgement

This project is developed as part of the **CS-221 Data Structures & Algorithms semester project** to demonstrate the practical implementation of fundamental data structures and algorithms using C++.

---

<p align="center">
  <b>🎓 University Course Registration System</b>
  <br>
  <i>Organizing Courses, Simplifying Registration, Applying DSA.</i>
  <br><br>
  ⭐ If you find this project interesting, consider giving the repository a star!
</p>
