"""
Task Management System - Python Interface
This module provides a Python interface to interact with the C++ backend
"""

import sqlite3
import json
from datetime import datetime
from typing import List, Dict, Optional


class TaskManager:
    """Python Task Manager Interface"""
    
    def __init__(self, db_path: str = "tasks.db"):
        """Initialize Task Manager with database path"""
        self.db_path = db_path
        self.conn = None
        self.cursor = None
    
    def initialize(self) -> bool:
        """Initialize database connection and create tables"""
        try:
            self.conn = sqlite3.connect(self.db_path)
            self.cursor = self.conn.cursor()
            
            # Enable foreign keys
            self.cursor.execute("PRAGMA foreign_keys = ON;")
            
            # Create tasks table
            self.cursor.execute("""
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
            """)
            
            self.conn.commit()
            print("Database initialized successfully!")
            return True
        except sqlite3.Error as e:
            print(f"Database error: {e}")
            return False
    
    def add_task(self, title: str, description: str = "", 
                 priority: str = "Medium", due_date: str = "") -> bool:
        """Add a new task"""
        try:
            created_at = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
            
            self.cursor.execute("""
                INSERT INTO tasks (title, description, priority, status, created_at, due_date)
                VALUES (?, ?, ?, 'Pending', ?, ?)
            """, (title, description, priority, created_at, due_date))
            
            self.conn.commit()
            print(f"Task '{title}' added successfully!")
            return True
        except sqlite3.Error as e:
            print(f"Error adding task: {e}")
            return False
    
    def get_all_tasks(self) -> List[Dict]:
        """Get all tasks"""
        try:
            self.cursor.execute("SELECT * FROM tasks ORDER BY created_at DESC")
            columns = [desc[0] for desc in self.cursor.description]
            tasks = [dict(zip(columns, row)) for row in self.cursor.fetchall()]
            return tasks
        except sqlite3.Error as e:
            print(f"Error retrieving tasks: {e}")
            return []
    
    def get_task(self, task_id: int) -> Optional[Dict]:
        """Get a specific task by ID"""
        try:
            self.cursor.execute("SELECT * FROM tasks WHERE id = ?", (task_id,))
            row = self.cursor.fetchone()
            
            if row:
                columns = [desc[0] for desc in self.cursor.description]
                return dict(zip(columns, row))
            return None
        except sqlite3.Error as e:
            print(f"Error retrieving task: {e}")
            return None
    
    def get_tasks_by_status(self, status: str) -> List[Dict]:
        """Get all tasks by status"""
        try:
            self.cursor.execute(
                "SELECT * FROM tasks WHERE status = ? ORDER BY priority DESC",
                (status,)
            )
            columns = [desc[0] for desc in self.cursor.description]
            tasks = [dict(zip(columns, row)) for row in self.cursor.fetchall()]
            return tasks
        except sqlite3.Error as e:
            print(f"Error retrieving tasks by status: {e}")
            return []
    
    def get_tasks_by_priority(self, priority: str) -> List[Dict]:
        """Get all tasks by priority"""
        try:
            self.cursor.execute(
                "SELECT * FROM tasks WHERE priority = ? ORDER BY created_at DESC",
                (priority,)
            )
            columns = [desc[0] for desc in self.cursor.description]
            tasks = [dict(zip(columns, row)) for row in self.cursor.fetchall()]
            return tasks
        except sqlite3.Error as e:
            print(f"Error retrieving tasks by priority: {e}")
            return []
    
    def update_task(self, task_id: int, title: str = None, description: str = None,
                    priority: str = None, status: str = None, due_date: str = None) -> bool:
        """Update a task"""
        try:
            task = self.get_task(task_id)
            if not task:
                print(f"Task with ID {task_id} not found")
                return False
            
            # Use existing values if not provided
            title = title or task['title']
            description = description or task['description']
            priority = priority or task['priority']
            status = status or task['status']
            due_date = due_date or task['due_date']
            
            self.cursor.execute("""
                UPDATE tasks 
                SET title = ?, description = ?, priority = ?, status = ?, due_date = ?
                WHERE id = ?
            """, (title, description, priority, status, due_date, task_id))
            
            self.conn.commit()
            print(f"Task {task_id} updated successfully!")
            return True
        except sqlite3.Error as e:
            print(f"Error updating task: {e}")
            return False
    
    def update_task_status(self, task_id: int, new_status: str) -> bool:
        """Update task status"""
        return self.update_task(task_id, status=new_status)
    
    def delete_task(self, task_id: int) -> bool:
        """Delete a task"""
        try:
            self.cursor.execute("DELETE FROM tasks WHERE id = ?", (task_id,))
            self.conn.commit()
            print(f"Task {task_id} deleted successfully!")
            return True
        except sqlite3.Error as e:
            print(f"Error deleting task: {e}")
            return False
    
    def get_statistics(self) -> Dict:
        """Get task statistics"""
        try:
            self.cursor.execute("SELECT COUNT(*) FROM tasks")
            total = self.cursor.fetchone()[0]
            
            pending = len(self.get_tasks_by_status("Pending"))
            in_progress = len(self.get_tasks_by_status("In Progress"))
            completed = len(self.get_tasks_by_status("Completed"))
            
            return {
                'total': total,
                'pending': pending,
                'in_progress': in_progress,
                'completed': completed
            }
        except sqlite3.Error as e:
            print(f"Error getting statistics: {e}")
            return {}
    
    def list_all_tasks(self) -> None:
        """Display all tasks in formatted output"""
        tasks = self.get_all_tasks()
        
        if not tasks:
            print("No tasks found.")
            return
        
        print("\n" + "="*60)
        print("ALL TASKS".center(60))
        print("="*60)
        
        for i, task in enumerate(tasks, 1):
            print(f"\n[{i}] ID: {task['id']}")
            print(f"    Title: {task['title']}")
            print(f"    Description: {task['description']}")
            print(f"    Priority: {task['priority']}")
            print(f"    Status: {task['status']}")
            print(f"    Created: {task['created_at']}")
            print(f"    Due Date: {task['due_date']}")
        
        print("\n" + "="*60 + "\n")
    
    def list_by_status(self, status: str) -> None:
        """Display tasks by status"""
        tasks = self.get_tasks_by_status(status)
        
        if not tasks:
            print(f"No tasks with status '{status}' found.")
            return
        
        print("\n" + "="*60)
        print(f"TASKS - {status}".center(60))
        print("="*60)
        
        for task in tasks:
            print(f"[ID: {task['id']}] {task['title']} (Priority: {task['priority']})")
        
        print("\n" + "="*60 + "\n")
    
    def show_statistics(self) -> None:
        """Display task statistics"""
        stats = self.get_statistics()
        
        print("\n" + "="*60)
        print("TASK STATISTICS".center(60))
        print("="*60)
        print(f"Total Tasks: {stats['total']}")
        print(f"Pending: {stats['pending']}")
        print(f"In Progress: {stats['in_progress']}")
        print(f"Completed: {stats['completed']}")
        print("="*60 + "\n")
    
    def export_to_json(self, filename: str = "tasks.json") -> bool:
        """Export all tasks to JSON file"""
        try:
            tasks = self.get_all_tasks()
            with open(filename, 'w') as f:
                json.dump(tasks, f, indent=4)
            print(f"Tasks exported to {filename} successfully!")
            return True
        except Exception as e:
            print(f"Error exporting to JSON: {e}")
            return False
    
    def import_from_json(self, filename: str) -> bool:
        """Import tasks from JSON file"""
        try:
            with open(filename, 'r') as f:
                tasks = json.load(f)
            
            for task in tasks:
                self.add_task(
                    task.get('title', ''),
                    task.get('description', ''),
                    task.get('priority', 'Medium'),
                    task.get('due_date', '')
                )
            
            print(f"Tasks imported from {filename} successfully!")
            return True
        except Exception as e:
            print(f"Error importing from JSON: {e}")
            return False
    
    def close(self) -> None:
        """Close database connection"""
        if self.conn:
            self.conn.close()
            print("Database connection closed.")


if __name__ == "__main__":
    # Example usage
    tm = TaskManager()
    
    if tm.initialize():
        # Add tasks
        tm.add_task("Complete project report", "Finish quarterly project report", "High", "2026-04-15")
        tm.add_task("Review code", "Review pull requests from team", "Medium")
        tm.add_task("Update documentation", "Update API documentation", "Low", "2026-04-20")
        
        # List all tasks
        tm.list_all_tasks()
        
        # Show statistics
        tm.show_statistics()
        
        # Update task status
        tm.update_task_status(1, "In Progress")
        
        # List by status
        tm.list_by_status("Pending")
        tm.list_by_status("In Progress")
        
        # Show updated statistics
        tm.show_statistics()
        
        # Export to JSON
        tm.export_to_json()
        
        # Close connection
        tm.close()
