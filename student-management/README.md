# Student Management System

A small console application for managing student records, written in C++17 on top of a real SQLite database.

## What it does

- Add a student (name, age, major, GPA)
- List every student
- Search students by name
- Update a student's GPA
- Delete a student

Everything is saved to `students.db`, so the data is still there the next time you run the program.

## How it is built

The code is split into three parts on purpose:

- `src/Student.h` — the data model. It holds the fields and knows how to print itself. It knows nothing about SQL.
- `src/Database.h` / `src/Database.cpp` — the data layer. It owns the SQLite connection and all the SQL. The rest of the program never writes SQL.
- `src/main.cpp` — the menu and the input handling.

All SQL uses prepared statements with bound parameters (`?`), never string concatenation, so a name like `O'Brien` or anything that looks like SQL is stored as plain text.

## Tech

C++17 · SQLite 3 · OOP · prepared statements

## Build and run

### 1. SQLite

`third_party/` already contains `sqlite3.c` and `sqlite3.h`, the SQLite amalgamation, so there is nothing to download. If you would rather not keep it in the repo, delete `third_party/` and get a fresh copy from https://www.sqlite.org/download.html.

### 2. Compile

SQLite is C, so `sqlite3.c` must be compiled as C and then linked with the C++ files.

Windows (MinGW / g++):

```
gcc -O2 -c third_party/sqlite3.c -Ithird_party -o sqlite3.o
g++ -std=c++17 src/main.cpp src/Database.cpp sqlite3.o -Ithird_party -o sms.exe
sms.exe
```

Linux / macOS / WSL:

```
gcc -O2 -c third_party/sqlite3.c -Ithird_party -o sqlite3.o
g++ -std=c++17 src/main.cpp src/Database.cpp sqlite3.o -Ithird_party -o sms
./sms
```

Or just run `make` on Linux / macOS / WSL.

## What I learned

- How to call a C library from C++ without breaking the type system
- How to talk to a real database from C++ with the SQLite C API
- Why prepared statements are safer than building SQL strings by hand
- How to keep a model, a data layer and a user interface apart
