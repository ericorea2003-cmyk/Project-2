/**
 * main.cpp
 * 
 * Description: Checks if a student is enrolled in a course, if the course is full, 
 * and if the waitlist is full.
 *
 * @Author: Eric Orea
 * @Date: 11/22/2026
 */

#include "RegistrationSystem.h"

int main() {
    // Creates the primary registration management system
    RegistrationSystem sys;

    // 1. Sets up available course offerings with designated seat capacities
    // CS101 has a capacity of 2 seats
    sys.createCourse("CS101", "Introduction to Programming", 2);
    // CS201 has a capacity of 1 seat
    sys.createCourse("CS201", "Data Structures & Algorithms", 1);

    // 2. Registers students into the system with unique IDs and names
    sys.registerStudent(1001, "Alice Smith");
    sys.registerStudent(1002, "Bob Jones");
    sys.registerStudent(1003, "Charlie Brown");
    sys.registerStudent(1004, "Juan carlos");

    // 3. Performs to see enrollments and verifies if waitlist is full 
    std::cout << "\n--- Enrolling Students ---\n";
   
    sys.enrollStudentInCourse(1001, "CS101");
    sys.enrollStudentInCourse(1002, "CS101");
  
    sys.enrollStudentInCourse(1003, "CS101");

   
    sys.enrollStudentInCourse(1001, "CS201");
    
    sys.enrollStudentInCourse(1004, "CS201");

    
    sys.displaySystemState();

   
    std::cout << "--- Testing Drops & Waitlist Advancement ---\n";
    // Alice drops CS101; Charlie (1003) should be automatically promoted from the waitlist
    sys.dropStudentFromCourse(1001, "CS101");

   
    sys.displaySystemState();

    return 0; 
}