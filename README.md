# Data Structures and Algorithms – Assignment 3
**Real-World Data Structures: Airport Check-in Counter Service Management System**

---

## Student & Course Information
* **Student Name:** Abdullah Nasar
* **University Roll Number:** F24-0935
* **Section:** Data Science (A)
* **Course:** Data Structures and Algorithms (Post-Midterm Assignment 3)
* **Department:** Department of Information Technology, University of Haripur
* **Repository URL:** https://github.com/abhazard9-svg/DSA-Assignment-3-F24-0935.git

---

## Personalized Parameters (Roll No: `F24-0935`)
* **RR (Last two digits):** `35`
* **T (Tens digit):** `3`
* **U (Units digit):** `5`
* **Assigned System (`U = 5`):** Airport Check-in Counter
* **Number of Records (\(N\)):** \(8 + (35 \bmod 5) = 8\) (`3501` to `3508`)
* **VIP Record ID:** `3599` (Priority `1`)
* **Existing SearchID:** `3504`
* **Missing SearchID:** `3500`

---

## Project Description
This project is a menu-driven C++ application simulating an **Airport Check-in Counter Service Management System**. All required data structures and algorithms are implemented completely from scratch using pointers, classes, structures, and dynamic memory allocation without using any built-in C++ STL containers (`std::queue`, `std::list`, `std::priority_queue`, etc.).

---

## Implemented Data Structures & Operations

### 1. Queue Using a Singly Linked List (`LinkedQueue`)
* **Principle:** First-In, First-Out (FIFO)
* **Operations:** `enqueue()`, `dequeue()`, `front()`, `rear()`, `isEmpty()`, `size()`, and `display()`
* **Workflow:** Enqueues all 8 passenger records in arrival order, dequeues the first 3 records step-by-step while tracking front/rear/size, empties the remaining queue, and demonstrates underflow handling on an empty queue.

### 2. Priority Queue Using a Sorted Singly Linked List (`SortedPriorityQueue`)
* **Principle:** Ascending priority order (`Priority 1` = Highest, `Priority 2` = Medium, `Priority 3` = Normal) with FIFO stability for equal priorities.
* **Operations:** `insert()`, `serveNext()`, `isEmpty()`, and `display()`
* **Workflow:** Inserts all 8 records individually while displaying the list state after each insertion, then serves and removes all passengers in strict priority order.

### 3. Double-Ended Queue / Deque (`DoublyDeque`)
* **Principle:** Doubly linked list supporting insertion and deletion at both `FRONT` and `REAR`.
* **Operations:** `insertFront()`, `insertRear()`, `deleteFront()`, `deleteRear()`, `isEmpty()`, and `display()`
* **Workflow:** Inserts all 8 standard passengers at the rear, inserts VIP passenger `3599` at the front, removes the last arrived record from the rear, and demonstrates front/rear operations.

### 4. Searching & Sorting Algorithms on Arrays
* **Linear Search (`linearSearch`):** Searches the unsorted passenger array for `3504` (existing) and `3500` (missing), displaying match status and exact comparison counts.
* **Bubble Sort (`bubbleSortByID`):** Sorts the passenger records in ascending order of Record ID without built-in sorting functions.
* **Binary Search (`binarySearch`):** Searches the sorted array for `3504` and `3500`, logging `low`, `mid`, and `high` indices at every iteration along with total comparisons.

---

## Repository Structure
```text
DSA-Assignment-3-F24-0935/
│
├── README.md
├── Source_Code/
│   └── Assignment3.cpp
├── Screenshots/
│   ├── Part1_Queue/
│   ├── Part2_Priority_Queue/
│   ├── Part3_Deque/
│   └── Part4_Searching/
└── Report/
    └── Assignment3_Report.pdf
```

---

## How to Compile and Run

### Prerequisites
* A C++ compiler supporting C++11 or later (`g++` via MinGW/GCC or `cl.exe` via MSVC).

### Compilation & Execution (Using g++)
1. Navigate to the source code folder:
   ```bash
   cd Source_Code
   ```
2. Compile the source code:
   ```bash
   g++ Assignment3.cpp -o Assignment3.exe
   ```
3. Run the executable:
   ```bash
   ./Assignment3.exe
   ```
4. Select options `1` through `4` from the interactive menu to execute each part, or `0` to exit.
