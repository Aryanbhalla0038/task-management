#include "../include/Database.h"
#include <iostream>
#include <ctime>

Database::Database(const std::string& path) : db(nullptr), db_path(path) {}

Database::~Database() {
    close();
}

bool Database::init() {
    int rc = sqlite3_open(db_path.c_str(), &db);
    
    if (rc) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    // Enable foreign keys
    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    
    const char* create_table_sql = R"(
        CREATE TABLE IF NOT EXISTS tasks (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title TEXT NOT NULL,
            description TEXT,
            priority TEXT NOT NULL DEFAULT 'Medium',
            status TEXT NOT NULL DEFAULT 'Pending',
            created_at TEXT NOT NULL,
            due_date TEXT,
            CONSTRAINT valid_priority CHECK (priority IN ('Low', 'Medium', 'High')),
            CONSTRAINT valid_status CHECK (status IN ('Pending', 'In Progress', 'Completed'))
        );
    )";
    
    char* err_msg = nullptr;
    int rc_exec = sqlite3_exec(db, create_table_sql, nullptr, nullptr, &err_msg);
    
    if (rc_exec != SQLITE_OK) {
        std::cerr << "SQL error: " << err_msg << std::endl;
        sqlite3_free(err_msg);
        return false;
    }
    
    std::cout << "Database initialized successfully!" << std::endl;
    return true;
}

bool Database::execute_sql(const std::string& sql, const char** err_msg) {
    if (!db) return false;
    
    char* local_err = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &local_err);
    
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << local_err << std::endl;
        if (err_msg) *err_msg = local_err;
        return false;
    }
    
    if (local_err) sqlite3_free(local_err);
    return true;
}

bool Database::create_task(const Task& task) {
    if (!db) return false;
    
    std::string sql = "INSERT INTO tasks (title, description, priority, status, created_at, due_date) VALUES ('" +
                      task.title + "', '" + task.description + "', '" + task.priority + "', '" + task.status + 
                      "', '" + task.created_at + "', '" + task.due_date + "');";
    
    return execute_sql(sql);
}

Task* Database::read_task(int id) {
    if (!db) return nullptr;
    
    sqlite3_stmt* stmt;
    std::string sql = "SELECT * FROM tasks WHERE id = " + std::to_string(id) + ";";
    
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return nullptr;
    }
    
    Task* task = nullptr;
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        task = new Task(
            sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6))
        );
    }
    
    sqlite3_finalize(stmt);
    return task;
}

LinkedList<Task> Database::read_all_tasks() {
    LinkedList<Task> tasks;
    
    if (!db) return tasks;
    
    sqlite3_stmt* stmt;
    const char* sql = "SELECT * FROM tasks ORDER BY created_at DESC;";
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return tasks;
    }
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Task task(
            sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6))
        );
        tasks.push_back(task);
    }
    
    sqlite3_finalize(stmt);
    return tasks;
}

bool Database::update_task(const Task& task) {
    if (!db) return false;
    
    std::string sql = "UPDATE tasks SET title = '" + task.title + 
                      "', description = '" + task.description +
                      "', priority = '" + task.priority +
                      "', status = '" + task.status +
                      "', due_date = '" + task.due_date +
                      "' WHERE id = " + std::to_string(task.id) + ";";
    
    return execute_sql(sql);
}

bool Database::delete_task(int id) {
    if (!db) return false;
    
    std::string sql = "DELETE FROM tasks WHERE id = " + std::to_string(id) + ";";
    return execute_sql(sql);
}

LinkedList<Task> Database::get_tasks_by_status(const std::string& status) {
    LinkedList<Task> tasks;
    
    if (!db) return tasks;
    
    sqlite3_stmt* stmt;
    std::string sql = "SELECT * FROM tasks WHERE status = '" + status + "' ORDER BY priority DESC;";
    
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return tasks;
    }
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Task task(
            sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6))
        );
        tasks.push_back(task);
    }
    
    sqlite3_finalize(stmt);
    return tasks;
}

LinkedList<Task> Database::get_tasks_by_priority(const std::string& priority) {
    LinkedList<Task> tasks;
    
    if (!db) return tasks;
    
    sqlite3_stmt* stmt;
    std::string sql = "SELECT * FROM tasks WHERE priority = '" + priority + "' ORDER BY created_at DESC;";
    
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return tasks;
    }
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Task task(
            sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6))
        );
        tasks.push_back(task);
    }
    
    sqlite3_finalize(stmt);
    return tasks;
}

int Database::get_task_count() {
    if (!db) return 0;
    
    sqlite3_stmt* stmt;
    const char* sql = "SELECT COUNT(*) FROM tasks;";
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return 0;
    }
    
    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }
    
    sqlite3_finalize(stmt);
    return count;
}

void Database::close() {
    if (db) {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool Database::is_open() const {
    return db != nullptr;
}
