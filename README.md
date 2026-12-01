# Student Course Registration System

## Compilation Instructions 

To compile the project, ensure you have a C++17 compatible compiler installed 

Design Overview & STL Usage

std::map: Used for student and course registries (studentRegistry, courseRegistry) to provide logarithmic time complexity  for searches, lookups, and ordered iterations.

std::set: Used for tracking enrolled student IDs inside Course and enrolled course codes inside Student to ensure uniqueness and fast insertions and deletions.

std::pair: Leveraged implicitly via map iterators and insertion return values like (std::pair<iterator, bool>).

std::queue: Implemented inside Course for managing student waitlists with strict First-In, First-Out (FIFO) ordering.

std::deque: Used for activityLogs in the registration system to support efficient sliding-window and logging with  appends and front truncations.
