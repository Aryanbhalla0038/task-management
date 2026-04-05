#include "../include/Database.h"
#include "../include/LinkedList.h"
#include "../include/TaskQueue.h"
#include <iostream>
#include <ctime>
#include <sstream>
#include <iomanip>

/**
 * Helper function to get current timestamp
 */
std::string get_current_timestamp() {
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

/**
 * Task Manager class
 */
class TaskManager {
private:
    Database db;
    TaskQueue pending_queue;
    
public:
    TaskManager(const std::string& db_path = "tasks.db") : db(db_path) {}
    
    /**
     * Initialize the system
     */
    bool initialize() {
        if (!db.init()) {
            std::cerr << "Failed to initialize database" << std::endl;
            return false;
        }
        
        // Load pending tasks into queue
        LinkedList<Task> pending_tasks = db.get_tasks_by_status("Pending");
        Node<Task>* node = pending_tasks.begin();
        while (node) {
            pending_queue.enqueue(node->data);
            node = node->next;
        }
        
        return true;
    }
    
    /**
     * Add new task
     */
    bool add_task(const std::string& title, const std::string& description,
                  const std::string& priority = "Medium", const std::string& due_date = "") {
        Task new_task;
        new_task.title = title;
        new_task.description = description;
        new_task.priority = priority;
        new_task.status = "Pending";
        new_task.created_at = get_current_timestamp();
        new_task.due_date = due_date;
        
        if (!db.create_task(new_task)) {
            std::cerr << "Failed to add task" << std::endl;
            return false;
        }
        
        pending_queue.enqueue(new_task);
        std::cout << "Task added successfully!" << std::endl;
        return true;
    }
    
    /**
     * List all tasks
     */
    void list_all_tasks() {
        LinkedList<Task> all_tasks = db.read_all_tasks();
        
        if (all_tasks.is_empty()) {
            std::cout << "No tasks found." << std::endl;
            return;
        }
        
        std::cout << "\n====== ALL TASKS ======" << std::endl;
        Node<Task>* node = all_tasks.begin();
        int index = 1;
        
        while (node) {
            std::cout << "\n[" << index << "] ID: " << node->data.id << std::endl;
            std::cout << "    Title: " << node->data.title << std::endl;
            std::cout << "    Description: " << node->data.description << std::endl;
            std::cout << "    Priority: " << node->data.priority << std::endl;
            std::cout << "    Status: " << node->data.status << std::endl;
            std::cout << "    Created: " << node->data.created_at << std::endl;
            std::cout << "    Due Date: " << node->data.due_date << std::endl;
            
            node = node->next;
            index++;
        }
        std::cout << "\n" << std::endl;
    }
    
    /**
     * List tasks by status
     */
    void list_by_status(const std::string& status) {
        LinkedList<Task> tasks = db.get_tasks_by_status(status);
        
        if (tasks.is_empty()) {
            std::cout << "No tasks with status '" << status << "' found." << std::endl;
            return;
        }
        
        std::cout << "\n====== TASKS - " << status << " ======" << std::endl;
        Node<Task>* node = tasks.begin();
        
        while (node) {
            std::cout << "[ID: " << node->data.id << "] " << node->data.title 
                      << " (Priority: " << node->data.priority << ")" << std::endl;
            node = node->next;
        }
        std::cout << "\n" << std::endl;
    }
    
    /**
     * Update task status
     */
    bool update_status(int task_id, const std::string& new_status) {
        Task* task_ptr = db.read_task(task_id);
        if (!task_ptr) {
            std::cerr << "Task not found" << std::endl;
            return false;
        }
        
        Task task = *task_ptr;
        delete task_ptr;
        
        task.status = new_status;
        
        if (!db.update_task(task)) {
            std::cerr << "Failed to update task status" << std::endl;
            return false;
        }
        
        std::cout << "Task status updated to: " << new_status << std::endl;
        return true;
    }
    
    /**
     * Update task
     */
    bool update_task(int task_id, const std::string& title, const std::string& description,
                     const std::string& priority, const std::string& due_date) {
        Task* task_ptr = db.read_task(task_id);
        if (!task_ptr) {
            std::cerr << "Task not found" << std::endl;
            return false;
        }
        
        Task task = *task_ptr;
        delete task_ptr;
        
        task.title = title;
        task.description = description;
        task.priority = priority;
        task.due_date = due_date;
        
        if (!db.update_task(task)) {
            std::cerr << "Failed to update task" << std::endl;
            return false;
        }
        
        std::cout << "Task updated successfully!" << std::endl;
        return true;
    }
    
    /**
     * Process pending tasks queue
     */
    void process_pending_queue() {
        if (pending_queue.is_empty()) {
            std::cout << "No pending tasks in queue." << std::endl;
            return;
        }
        
        std::cout << "\n====== PROCESSING PENDING QUEUE ======" << std::endl;
        int count = pending_queue.get_size();
        
        for (int i = 0; i < count; i++) {
            const Task* task = pending_queue.peek();
            if (task) {
                std::cout << "[" << (i + 1) << "/" << count << "] " << task->title << std::endl;
            }
            Task* processed = pending_queue.dequeue();
            delete processed;
        }
        
        std::cout << "Queue processing complete!" << std::endl;
    }
    
    /**
     * Delete task
     */
    bool delete_task(int task_id) {
        if (!db.delete_task(task_id)) {
            std::cerr << "Failed to delete task" << std::endl;
            return false;
        }
        
        std::cout << "Task deleted successfully!" << std::endl;
        return true;
    }
    
    /**
     * Get task statistics
     */
    void show_statistics() {
        LinkedList<Task> pending = db.get_tasks_by_status("Pending");
        LinkedList<Task> in_progress = db.get_tasks_by_status("In Progress");
        LinkedList<Task> completed = db.get_tasks_by_status("Completed");
        
        int total = db.get_task_count();
        
        std::cout << "\n====== TASK STATISTICS ======" << std::endl;
        std::cout << "Total Tasks: " << total << std::endl;
        std::cout << "Pending: " << pending.get_size() << std::endl;
        std::cout << "In Progress: " << in_progress.get_size() << std::endl;
        std::cout << "Completed: " << completed.get_size() << std::endl;
        std::cout << "\n" << std::endl;
    }
    
    /**
     * Close database
     */
    void close() {
        db.close();
    }
};

/**
 * Main function for C++ backend testing
 */
int main() {
    TaskManager tm;
    
    if (!tm.initialize()) {
        std::cerr << "Failed to initialize Task Manager" << std::endl;
        return 1;
    }
    
    // Add sample tasks
    tm.add_task("Complete project report", "Finish quarterly project report", "High", "2026-04-15");
    tm.add_task("Review code", "Review pull requests from team", "Medium");
    tm.add_task("Update documentation", "Update API documentation", "Low", "2026-04-20");
    
    // List all tasks
    tm.list_all_tasks();
    
    // Show statistics
    tm.show_statistics();
    
    // Update task status
    tm.update_status(1, "In Progress");
    
    // List by status
    tm.list_by_status("Pending");
    tm.list_by_status("In Progress");
    
    // Show updated statistics
    tm.show_statistics();
    
    tm.close();
    return 0;
}
