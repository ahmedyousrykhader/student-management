#include <iostream>
#include <limits>
#include <string>

#include "Database.h"
#include "Student.h"

namespace {

int readInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number.\n";
    }
}

double readDouble(const std::string& prompt) {
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number.\n";
    }
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

void printMenu() {
    std::cout << "\n--- Student Management System ---\n"
              << "1. Add a student\n"
              << "2. List all students\n"
              << "3. Search by name\n"
              << "4. Update a student's GPA\n"
              << "5. Delete a student\n"
              << "0. Exit\n";
}

void printAll(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students yet.\n";
        return;
    }
    for (const Student& student : students) {
        student.print();
    }
    std::cout << "(" << students.size() << " student(s))\n";
}

}  // namespace

int main() {
    Database db("students.db");
    db.createTable();

    while (true) {
        printMenu();
        const int choice = readInt("Choice: ");

        if (choice == 0) {
            std::cout << "Bye.\n";
            break;
        }

        switch (choice) {
            case 1: {
                const std::string name = readLine("Name: ");
                const int age = readInt("Age: ");
                const std::string major = readLine("Major: ");
                const double gpa = readDouble("GPA: ");

                Student student(0, name, age, major, gpa);
                if (db.addStudent(student)) {
                    std::cout << "Added with id #" << student.getId() << "\n";
                } else {
                    std::cout << "Could not add the student.\n";
                }
                break;
            }
            case 2:
                printAll(db.getAllStudents());
                break;
            case 3: {
                const std::string text = readLine("Name contains: ");
                printAll(db.searchByName(text));
                break;
            }
            case 4: {
                const int id = readInt("Student id: ");
                std::vector<Student> all = db.getAllStudents();
                bool found = false;
                for (Student& student : all) {
                    if (student.getId() == id) {
                        student.setGpa(readDouble("New GPA: "));
                        if (db.updateStudent(student)) {
                            std::cout << "Updated.\n";
                        } else {
                            std::cout << "Could not update.\n";
                        }
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    std::cout << "No student with that id.\n";
                }
                break;
            }
            case 5: {
                const int id = readInt("Student id: ");
                if (db.deleteStudent(id)) {
                    std::cout << "Deleted.\n";
                } else {
                    std::cout << "Could not delete.\n";
                }
                break;
            }
            default:
                std::cout << "Unknown choice.\n";
        }
    }
    return 0;
}
