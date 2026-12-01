/**
 * Student.h
 *
 * Description: provides methods to enroll and drop courses. Each student has a unique ID, name, and a set of enrolled course codes.
 * And also provides methods to retrieve student information and print their details.
 *
 * @Author: Eric Orea 
 * @Date: 11/22/2026
 */

#pragma once
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <set>
#include <iostream>

 // Represents an individual student and tracks their registered courses and creates a unique id
class Student {
private:
    int id;                                
    std::string name;                     
    std::set<std::string> enrolledCourses; 

public:
	// Returns ids of the students and their names ect
    Student() : id(0), name("") {}

   
    Student(int sId, const std::string& sName) : id(sId), name(sName) {}

    
    int getId() const { return id; }

    
    const std::string& getName() const { return name; }

    
    const std::set<std::string>& getEnrolledCourses() const { return enrolledCourses; }

    // Inserts a course code into the set; std::set automatically to prevent duplicates
    void enrollCourse(const std::string& courseCode) {
        enrolledCourses.insert(courseCode);
    }

    // Removes a course code from the set if the student is currently enrolled
    void dropCourse(const std::string& courseCode) {
        enrolledCourses.erase(courseCode);
    }

    // Prints the student's ID, name, and complete list of enrolled courses to the console
    void print() const {
        std::cout << "Student ID: " << id << " | Name: " << name << " | Courses Enrolled: ";
        if (enrolledCourses.empty()) {
            std::cout << "None";
        }
        else {
            for (const auto& c : enrolledCourses) {
                std::cout << c << " ";
            }
        }
        std::cout << "\n";
    }
};

#endif 