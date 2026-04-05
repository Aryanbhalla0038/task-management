#ifndef DATABASE_H
#define DATABASE_H

#include "Task.h"
#include "LinkedList.h"
#include <vector>
#include <sqlite3.h>
#include <string>

/**
 * SQLite Database Manager for Task Management
 */
class Database {
private:
    sqlite3* db;
    std::string db_path;
    
    /**
     * Execute SQL statement
     */
    bool execute_sql(const std::string& sql, const char** err_msg = nullptr);
    
public:
    Database(const std::string& path = "tasks.db");
    ~Database();
    
    /**
     * Initialize and create database tables
     */
    bool init();
    
    /**
     * Create new task
     */
    bool create_task(const Task& task);
    
    /**
     * Read task by ID
     */
    Task* read_task(int id);
    
    /**
     * Read all tasks into LinkedList
     */
    LinkedList<Task> read_all_tasks();
    
    /**
     * Update task
     */
    bool update_task(const Task& task);
    
    /**
     * Delete task by ID
     */
    bool delete_task(int id);
    
    /**
     * Get all tasks by status
     */
    LinkedList<Task> get_tasks_by_status(const std::string& status);
    
    /**
     * Get all tasks by priority
     */
    LinkedList<Task> get_tasks_by_priority(const std::string& priority);
    
    /**
     * Get task count
     */
    int get_task_count();
    
    /**
     * Close database connection
     */
    void close();
    
    /**
     * Check if database is open
     */
    bool is_open() const;
};

#endif
