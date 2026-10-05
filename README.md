# MiniDB - A Lightweight Database Management System in C++
A lightweight, command-line-based database management system built using C++. MiniDB allows users to create and manage tables, insert and retrieve records, perform SQL-like queries, and store data using file handling. This project is designed to understand core database concepts, object-oriented programming, data structures, and query processing by building a simple database engine from scratch.

## Features

* **Table Management**
  * Create tables with custom columns.
  * Drop tables.
  * Add and remove columns.
  * Show all tables.
  * Display table structure.

* **Data Manipulation**
  * Insert records into tables.
  * Update existing records.
  * Delete records.
  * Delete records using conditions.

* **Data Retrieval**
  * Select all records.
  * Select specific columns.
  * Filter records using `WHERE`.
  * Support multiple conditions using `AND` and `OR`.
  * Sort records using `ORDER BY`.
  * Limit the number of results using `LIMIT`.
  * Retrieve distinct values.

* **Advanced Query Operations**
  * Aggregate functions such as `COUNT`, `MAX`, `MIN`, and `AVG`.
  * Group records using `GROUP BY`.
  * Search records.
  * Advanced SELECT queries combining filtering, sorting, and limits.

* **Data Persistence**
  * Save table data to local files.
  * Load previously saved tables.
  * Maintain data between program executions.

* **Command-Line Interface**
  * Interactive command-based environment.
  * SQL-inspired syntax.
  * Simple and lightweight execution.

## Technologies Used

* **Language:** Core C++
* **Data Structures:** Vector, Unordered Map
* **Concepts:** Object-Oriented Programming, File Handling, Iterators, Query Processing
* **Compiler:** GCC / MinGW

## 📁 Project Structure
MiniDB/
│
├── include/
│   ├── Database.h
│   ├── Table.h
│   ├── Row.h
│   └── Storage.h
│
├── src/
│   ├── main.cpp
│   ├── Database.cpp
│   ├── Table.cpp
│   └── Storage.cpp
│
├── data/
│   └── (Saved database files)
│
├── .gitignore
└── README.md
**Note: Adjust the file structure to match your actual project files.**

## ⚙️ Installation and Setup
### 1. Clone the repository
```bash
git clone https://github.com/Gautam-maker-ai/MiniDB.git
```

### 2. Navigate to the project directory
```bash
cd MiniDB
```

### 3. Compile the project
Using GCC:
```bash
g++ src/main.cpp src/Database.cpp src/Table.cpp src/Storage.cpp -Iinclude -o MiniDB
```

### 4. Run the application
On Windows:
```powershell
.\MiniDB.exe
```
On Linux/macOS:
```bash
./MiniDB
```

## 💻 Usage and Examples
Start MiniDB and use the following commands in its interactive environment.

### Create a table
```sql
CREATE TABLE Students (ID, NAME, AGE)
```

### Insert records
```sql
INSERT INTO Students VALUES (1, Aman, 18)
INSERT INTO Students VALUES (2, Bhavi, 20)
INSERT INTO Students VALUES (3, Chunu, 23)
```

### Display all records
```sql
SELECT * FROM Students
```

### Filter records
```sql
SELECT * FROM Students WHERE AGE > 20
```

### Sort records
```sql
SELECT * FROM Students ORDER BY AGE DESC
```

### Limit results
```sql
SELECT * FROM Students LIMIT 2
```

### Combine filtering, sorting, and limiting
```sql
SELECT NAME, AGE FROM Students WHERE AGE > 18 ORDER BY AGE DESC LIMIT 2
```

### Update records
```sql
UPDATE Students SET AGE = 21 WHERE ID = 2
```

### Delete records
```sql
DELETE FROM Students WHERE ID = 3
```

### Show all tables
```sql
SHOW TABLES
```

### Save and load data
```sql
SAVE Students
LOAD Students
```

**Command syntax may differ slightly depending on the current implementation. Use only commands supported by your current parser.**

## Concepts Learned

Building MiniDB provides practical experience with:

* Object-oriented programming in C++.
* Managing data using vectors and unordered maps.
* Designing a simple database architecture.
* Implementing SQL-like command parsing.
* Searching and filtering records.
* Sorting and aggregating data.
* File handling and data persistence.
* Separating responsibilities across classes and modules.

## Future Improvements

* Improve SQL query parsing.
* Add support for more complex queries.
* Implement indexing for faster lookups.
* Add primary key and constraint support.
* Improve error handling and validation.
* Optimize query execution.
* Introduce a more structured storage engine.

## Author

**Gautam Dhiman**

B.Tech CSE (Data Science) Student | C++ Developer

* GitHub: [Gautam-maker-ai](https://github.com/Gautam-maker-ai)
* LinkedIn: [Gautam Dhiman](https://linkedin.com/in/gautam-dhiman-585b0b313)
* Portfolio: [Gautam Dhiman](https://mine-portfolio-rose.vercel.app/)
---


⭐ If you find this project interesting, consider giving it a star!
