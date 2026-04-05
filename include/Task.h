#ifndef TASK_H
#define TASK_H

#include <string>
#include <ctime>

/**
 * Task structure representing a single task
 */
struct Task {
    int id;
    std::string title;
    std::string description;
    std::string priority;      // Low, Medium, High
    std::string status;        // Pending, In Progress, Completed
    std::string created_at;
    std::string due_date;
    
    Task() : id(0) {}
    
    Task(int id, const std::string& title, const std::string& desc,
         const std::string& priority, const std::string& status,
         const std::string& created_at, const std::string& due_date)
        : id(id), title(title), description(desc), priority(priority),
          status(status), created_at(created_at), due_date(due_date) {}
};

#endif
