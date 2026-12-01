/**
 * RegistrationSystem.h
 *
 * Description: provides methods to manage student registrations, course enrollments, waitlists, and system activity logs. 
 * It maintains a registry of students and courses, and provides functionality to enroll/drop students from courses while handling waitlist promotions.
 * 
 * @Author: Eric Orea
 * @Date: 11/22/2026
 */

#pragma once
#ifndef REGISTRATIONSYSTEM_H
#define REGISTRATIONSYSTEM_H

#include <map>
#include <deque>
#include <utility>
#include <string>
#include <iostream>
#include "Student.h"
#include "Course.h"

// Coordinates between course registrations, waitlists, student rosters, and system activity logs ***
class RegistrationSystem {
private:
   
    std::map<int, Student> studentRegistry;

    
    std::map<std::string, Course> courseRegistry;

    
    std::deque<std::string> activityLogs;

   
    const size_t MAX_LOG_SIZE = 100;

    
    void logAction(const std::string& log) {
        activityLogs.push_back(log);
        if (activityLogs.size() > MAX_LOG_SIZE) {
            activityLogs.pop_front();
        }
    }

public:
    // Adds a new student to the registry if their ID is unique
    void registerStudent(int id, const std::string& name) {
       
        auto result = studentRegistry.emplace(id, Student(id, name));
        if (result.second) {
            logAction("Registered Student: ID " + std::to_string(id) + " (" + name + ")");
        }
        else {
            std::cout << "Error: Student with ID " << id << " already exists.\n";
        }
    }

    // Creates a new course entry with a given code, title, and seat limit
    void createCourse(const std::string& code, const std::string& title, size_t capacity) {
        
        auto result = courseRegistry.emplace(code, Course(code, title, capacity));
        if (result.second) {
            logAction("Created Course: " + code + " (" + title + ") with capacity " + std::to_string(capacity));
        }
        else {
            std::cout << "Error: Course " << code << " already exists.\n";
        }
    }

    // Enrolls a student in a course, or adds them to the waitlist if the course is full
    void enrollStudentInCourse(int studentId, const std::string& courseCode) {
       
        auto studentIt = studentRegistry.find(studentId);
        auto courseIt = courseRegistry.find(courseCode);

        if (studentIt == studentRegistry.end()) {
            std::cout << "Error: Student ID " << studentId << " not found.\n";
            return;
        }
        if (courseIt == courseRegistry.end()) {
            std::cout << "Error: Course " << courseCode << " not found.\n";
            return;
        }

        Course& course = courseIt->second;
        Student& student = studentIt->second;

        // Prevent duplicate enrollments
        if (course.isEnrolled(studentId)) {
            std::cout << "Student " << studentId << " is already enrolled in " << courseCode << ".\n";
            return;
        }

        // Attempt enrollment; if full, place student onto the course waitlist
        if (course.addStudent(studentId)) {
            student.enrollCourse(courseCode);
            logAction("Enrolled: Student " + std::to_string(studentId) + " into " + courseCode);
            std::cout << "Successfully enrolled Student " << studentId << " into " << courseCode << ".\n";
        }
        else {
            course.addToWaitlist(studentId);
            logAction("Waitlisted: Student " + std::to_string(studentId) + " for " + courseCode);
            std::cout << "Course " << courseCode << " is full. Student " << studentId << " added to waitlist.\n";
        }
    }

    // Removes an enrolled student from a course and automatically promotes the next student on the waitlist
    void dropStudentFromCourse(int studentId, const std::string& courseCode) {
        
        auto studentIt = studentRegistry.find(studentId);
        auto courseIt = courseRegistry.find(courseCode);

        if (studentIt == studentRegistry.end() || courseIt == courseRegistry.end()) {
            std::cout << "Error: Invalid Student ID or Course Code.\n";
            return;
        }

        Course& course = courseIt->second;
        Student& student = studentIt->second;

        // Attempts to remove student from the course roster
        if (course.dropStudent(studentId)) {
            student.dropCourse(courseCode);
            logAction("Dropped: Student " + std::to_string(studentId) + " from " + courseCode);
            std::cout << "Student " << studentId << " successfully dropped " << courseCode << ".\n";

            // If a waitlisted student exists, move them onto the newly opened seat
            int nextId = course.popNextWaitlisted();
            if (nextId != -1) {
                course.addStudent(nextId);
                studentRegistry[nextId].enrollCourse(courseCode);
                logAction("Promoted: Student " + std::to_string(nextId) + " from waitlist to enrolled in " + courseCode);
                std::cout << "Student " << nextId << " promoted from waitlist to enrolled in " << courseCode << ".\n";
            }
        }
        else {
            std::cout << "Student " << studentId << " was not enrolled in " << courseCode << ".\n";
        }
    }

    // Outputs the current state of all courses, registered students, and recent logs
    void displaySystemState() const {
        std::cout << "\n================= SYSTEM STATUS =================\n";
        std::cout << "-- Courses --\n";
        for (const auto& pair : courseRegistry) {
            pair.second.printDetails();
        }
        std::cout << "\n-- Students --\n";
        for (const auto& pair : studentRegistry) {
            pair.second.print();
        }
        std::cout << "\n-- Recent Activity Logs (" << activityLogs.size() << ") --\n";
        for (const auto& log : activityLogs) {
            std::cout << "[LOG] " << log << "\n";
        }
        std::cout << "=================================================\n\n";
    }
};

#endif 