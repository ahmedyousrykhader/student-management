#include "Database.h"

#include <sqlite3.h>

#include <stdexcept>

Database::Database(const std::string& path) {
    if (sqlite3_open(path.c_str(), &db_) != SQLITE_OK) {
        throw std::runtime_error("Cannot open database " + path + ": " +
                                 sqlite3_errmsg(db_));
    }
}

Database::~Database() {
    if (db_) {
        sqlite3_close(db_);
    }
}

void Database::createTable() {
    const char* sql =
        "CREATE TABLE IF NOT EXISTS students ("
        "  id    INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name  TEXT    NOT NULL,"
        "  age   INTEGER NOT NULL,"
        "  major TEXT    NOT NULL,"
        "  gpa   REAL    NOT NULL"
        ");";

    char* error = nullptr;
    if (sqlite3_exec(db_, sql, nullptr, nullptr, &error) != SQLITE_OK) {
        std::string message = error ? error : "unknown error";
        sqlite3_free(error);
        throw std::runtime_error("createTable failed: " + message);
    }
}

bool Database::addStudent(Student& student) {
    const char* sql = "INSERT INTO students (name, age, major, gpa) VALUES (?, ?, ?, ?);";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, student.getName().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, student.getAge());
    sqlite3_bind_text(stmt, 3, student.getMajor().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, student.getGpa());

    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);

    if (ok) {
        student.setId(static_cast<int>(sqlite3_last_insert_rowid(db_)));
    }
    return ok;
}

namespace {

Student readRow(sqlite3_stmt* stmt) {
    return Student(sqlite3_column_int(stmt, 0),
                   reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
                   sqlite3_column_int(stmt, 2),
                   reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)),
                   sqlite3_column_double(stmt, 4));
}

}  // namespace

std::vector<Student> Database::getAllStudents() {
    std::vector<Student> students;

    const char* sql = "SELECT id, name, age, major, gpa FROM students ORDER BY id;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return students;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        students.push_back(readRow(stmt));
    }
    sqlite3_finalize(stmt);
    return students;
}

std::vector<Student> Database::searchByName(const std::string& text) {
    std::vector<Student> students;

    const char* sql =
        "SELECT id, name, age, major, gpa FROM students WHERE name LIKE ? ORDER BY id;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return students;
    }

    const std::string pattern = "%" + text + "%";
    sqlite3_bind_text(stmt, 1, pattern.c_str(), -1, SQLITE_TRANSIENT);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        students.push_back(readRow(stmt));
    }
    sqlite3_finalize(stmt);
    return students;
}

bool Database::updateStudent(const Student& student) {
    const char* sql = "UPDATE students SET name = ?, age = ?, major = ?, gpa = ? WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, student.getName().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, student.getAge());
    sqlite3_bind_text(stmt, 3, student.getMajor().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, student.getGpa());
    sqlite3_bind_int(stmt, 5, student.getId());

    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

bool Database::deleteStudent(int id) {
    const char* sql = "DELETE FROM students WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);

    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}
