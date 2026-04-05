"""
Task Management System - REST API
Flask-based REST API for the task management system
"""

from flask import Flask, request, jsonify
import sqlite3
import sys
import os

# Add python directory to path
sys.path.insert(0, os.path.dirname(__file__))

from task_manager import TaskManager

app = Flask(__name__)
tm = TaskManager("tasks.db")

# Initialize on startup
if not tm.initialize():
    print("Warning: Database initialization failed")

# ==================== TASK ENDPOINTS ====================

@app.route('/api/tasks', methods=['GET'])
def get_tasks():
    """Get all tasks with optional filtering"""
    status = request.args.get('status')
    priority = request.args.get('priority')
    
    if status:
        tasks = tm.get_tasks_by_status(status)
    elif priority:
        tasks = tm.get_tasks_by_priority(priority)
    else:
        tasks = tm.get_all_tasks()
    
    return jsonify(tasks), 200


@app.route('/api/tasks/<int:task_id>', methods=['GET'])
def get_task(task_id):
    """Get a specific task"""
    task = tm.get_task(task_id)
    
    if task:
        return jsonify(task), 200
    return jsonify({'error': 'Task not found'}), 404


@app.route('/api/tasks', methods=['POST'])
def create_task():
    """Create a new task"""
    data = request.get_json()
    
    required_fields = ['title']
    if not all(field in data for field in required_fields):
        return jsonify({'error': 'Missing required fields'}), 400
    
    title = data.get('title')
    description = data.get('description', '')
    priority = data.get('priority', 'Medium')
    due_date = data.get('due_date', '')
    
    if tm.add_task(title, description, priority, due_date):
        return jsonify({'message': 'Task created successfully'}), 201
    return jsonify({'error': 'Failed to create task'}), 500


@app.route('/api/tasks/<int:task_id>', methods=['PUT'])
def update_task(task_id):
    """Update a task"""
    data = request.get_json()
    
    title = data.get('title')
    description = data.get('description')
    priority = data.get('priority')
    status = data.get('status')
    due_date = data.get('due_date')
    
    if tm.update_task(task_id, title, description, priority, status, due_date):
        return jsonify({'message': 'Task updated successfully'}), 200
    return jsonify({'error': 'Failed to update task'}), 500


@app.route('/api/tasks/<int:task_id>/status', methods=['PATCH'])
def update_task_status(task_id):
    """Update task status"""
    data = request.get_json()
    new_status = data.get('status')
    
    if not new_status:
        return jsonify({'error': 'Status is required'}), 400
    
    if tm.update_task_status(task_id, new_status):
        return jsonify({'message': 'Task status updated successfully'}), 200
    return jsonify({'error': 'Failed to update task status'}), 500


@app.route('/api/tasks/<int:task_id>', methods=['DELETE'])
def delete_task(task_id):
    """Delete a task"""
    if tm.delete_task(task_id):
        return jsonify({'message': 'Task deleted successfully'}), 200
    return jsonify({'error': 'Failed to delete task'}), 500


# ==================== STATISTICS ENDPOINTS ====================

@app.route('/api/statistics', methods=['GET'])
def get_statistics():
    """Get task statistics"""
    stats = tm.get_statistics()
    return jsonify(stats), 200


# ==================== HEALTH CHECK ====================

@app.route('/api/health', methods=['GET'])
def health_check():
    """Health check endpoint"""
    return jsonify({'status': 'OK', 'message': 'Task Management System API'}), 200


# ==================== ERROR HANDLERS ====================

@app.errorhandler(404)
def not_found(error):
    """Handle 404 errors"""
    return jsonify({'error': 'Endpoint not found'}), 404


@app.errorhandler(500)
def internal_error(error):
    """Handle 500 errors"""
    return jsonify({'error': 'Internal server error'}), 500


# ==================== CLEANUP ====================

@app.teardown_appcontext
def close_db(error):
    """Close database connection on app shutdown"""
    tm.close()


if __name__ == '__main__':
    app.run(debug=True, port=5000)
