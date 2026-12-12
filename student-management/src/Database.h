#pragma once

#include <string>
#include <vector>

#include "Student.h"

struct sqlite3;

// Owns the connection to the SQLite file and hides all SQL from the rest of the app.
// The rest of the program only talks to Student objects.
class Database {
public:
    explicit Database(const std::string& path);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    void createTable();

    bool addStudent(Student& student);            // fills in the new id
    std::vector<Student> getAllStudents();
    std::vector<Student> searchByName(const std::string& text);
    bool updateStudent(const Student& student);
    bool deleteStudent(int id);

private:
    sqlite3* db_ = nullptr;
};
