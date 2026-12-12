#pragma once

#include <iostream>
#include <string>

// A single student record.
// Kept as a plain data class: it holds the data and knows how to print itself,
// but it does not know anything about the database.
class Student {
public:
    Student() = default;

    Student(int id, std::string name, int age, std::string major, double gpa)
        : id_(id), name_(std::move(name)), age_(age), major_(std::move(major)), gpa_(gpa) {}

    int getId() const { return id_; }
    const std::string& getName() const { return name_; }
    int getAge() const { return age_; }
    const std::string& getMajor() const { return major_; }
    double getGpa() const { return gpa_; }

    void setId(int id) { id_ = id; }
    void setName(const std::string& name) { name_ = name; }
    void setAge(int age) { age_ = age; }
    void setMajor(const std::string& major) { major_ = major; }
    void setGpa(double gpa) { gpa_ = gpa; }

    void print() const {
        std::cout << "#" << id_ << "  " << name_
                  << "  |  age " << age_
                  << "  |  " << major_
                  << "  |  GPA " << gpa_ << "\n";
    }

private:
    int id_ = 0;
    std::string name_;
    int age_ = 0;
    std::string major_;
    double gpa_ = 0.0;
};
