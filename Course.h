/**
 * Course.h
 *
 * Description: provides methods to manage course enrollment, waitlists, and student rosters. Each course has a unique code, 
 * title, capacity, and maintains a set of enrolled student IDs, and a FIFO waitlist.
 *
 * @Author: Eric Orea
 * @Date: 11/22/2026
 */

#pragma once
#ifndef COURSE_H 
#define COURSE_H

#include <string>
#include <set>
#include <queue>
#include <iostream>

// Represents an academic course, managing its capacity, enrolled roster, waitlist and 
// has a set of unique enrolled student IDs 
class Course {
private:
    std::string courseCode;           
    std::string title;                
    size_t capacity;                  
    std::set<int> enrolledStudentIds; 
    std::queue<int> waitlist;         

public:
    //  initializes a course with code, Returns a constant reference ect
    Course() : courseCode(""), title(""), capacity(0) {}

    
    Course(const std::string& code, const std::string& t, size_t cap)
        : courseCode(code), title(t), capacity(cap) {
    }

    const std::string& getCourseCode() const { return courseCode; }

    
    const std::string& getTitle() const { return title; }

   
    size_t getCapacity() const { return capacity; }

    
    const std::set<int>& getEnrolledStudents() const { return enrolledStudentIds; }

    
    size_t getWaitlistSize() const { return waitlist.size(); }

    
    bool isFull() const {
        return enrolledStudentIds.size() >= capacity;
    }

    
    bool isEnrolled(int studentId) const {
        return enrolledStudentIds.find(studentId) != enrolledStudentIds.end();
    }

  
    bool addStudent(int studentId) {
        if (!isFull()) {
            enrolledStudentIds.insert(studentId);
            return true;
        }
        return false;
    }

    // Adds a student ID to the end of the FIFO waitlist
    void addToWaitlist(int studentId) {
        waitlist.push(studentId);
    }

    
    int popNextWaitlisted() {
        if (waitlist.empty()) return -1;
        int nextId = waitlist.front();
        waitlist.pop();
        return nextId;
    }

    
    bool dropStudent(int studentId) {
        auto it = enrolledStudentIds.find(studentId);
        if (it != enrolledStudentIds.end()) {
            enrolledStudentIds.erase(it);
            return true;
        }
        return false;
    }

    // Displays course code, title, enrollment status, waitlist count, and enrolled student IDs
    void printDetails() const {
        std::cout << "Course: " << courseCode << " - " << title
            << " [Capacity: " << enrolledStudentIds.size() << "/" << capacity
            << " | Waitlisted: " << waitlist.size() << "]\n";
        std::cout << "  Enrolled IDs: ";
        if (enrolledStudentIds.empty()) {
            std::cout << "None";
        }
        else {
            for (int id : enrolledStudentIds) std::cout << id << " ";
        }
        std::cout << "\n";
    }
};

#endif 