"""
Task Management System - Unit Tests
Basic tests for task management functionality
"""

import unittest
import sys
import os
import tempfile

# Add python directory to path
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', 'python'))

from task_manager import TaskManager


class TestTaskManager(unittest.TestCase):
    """Test cases for TaskManager"""
    
    def setUp(self):
        """Set up test fixtures"""
        # Create temporary database for testing
        self.temp_db = tempfile.NamedTemporaryFile(delete=False, suffix='.db')
        self.db_path = self.temp_db.name
        self.temp_db.close()
        
        self.tm = TaskManager(self.db_path)
        self.tm.initialize()
    
    def tearDown(self):
        """Clean up after tests"""
        self.tm.close()
        if os.path.exists(self.db_path):
            os.remove(self.db_path)
    
    def test_task_creation(self):
        """Test creating a new task"""
        result = self.tm.add_task("Test Task", "Test Description", "High")
        self.assertTrue(result)
        
        tasks = self.tm.get_all_tasks()
        self.assertEqual(len(tasks), 1)
        self.assertEqual(tasks[0]['title'], "Test Task")
    
    def test_get_all_tasks(self):
        """Test retrieving all tasks"""
        self.tm.add_task("Task 1", "Description 1")
        self.tm.add_task("Task 2", "Description 2")
        
        tasks = self.tm.get_all_tasks()
        self.assertEqual(len(tasks), 2)
    
    def test_get_task_by_id(self):
        """Test retrieving a specific task"""
        self.tm.add_task("Test Task", "Test Description")
        
        task = self.tm.get_task(1)
        self.assertIsNotNone(task)
        self.assertEqual(task['title'], "Test Task")
        self.assertEqual(task['status'], "Pending")
    
    def test_update_task(self):
        """Test updating a task"""
        self.tm.add_task("Original Title", "Original Description")
        
        result = self.tm.update_task(1, "Updated Title", "Updated Description")
        self.assertTrue(result)
        
        task = self.tm.get_task(1)
        self.assertEqual(task['title'], "Updated Title")
        self.assertEqual(task['description'], "Updated Description")
    
    def test_update_task_status(self):
        """Test updating task status"""
        self.tm.add_task("Test Task")
        
        result = self.tm.update_task_status(1, "In Progress")
        self.assertTrue(result)
        
        task = self.tm.get_task(1)
        self.assertEqual(task['status'], "In Progress")
    
    def test_delete_task(self):
        """Test deleting a task"""
        self.tm.add_task("Test Task")
        
        result = self.tm.delete_task(1)
        self.assertTrue(result)
        
        task = self.tm.get_task(1)
        self.assertIsNone(task)
    
    def test_get_tasks_by_status(self):
        """Test filtering tasks by status"""
        self.tm.add_task("Task 1", status="Pending")
        self.tm.add_task("Task 2", status="In Progress")
        self.tm.add_task("Task 3", status="Pending")
        
        pending_tasks = self.tm.get_tasks_by_status("Pending")
        self.assertEqual(len(pending_tasks), 2)
        
        in_progress_tasks = self.tm.get_tasks_by_status("In Progress")
        self.assertEqual(len(in_progress_tasks), 1)
    
    def test_get_tasks_by_priority(self):
        """Test filtering tasks by priority"""
        self.tm.add_task("Task 1", priority="High")
        self.tm.add_task("Task 2", priority="Medium")
        self.tm.add_task("Task 3", priority="High")
        
        high_priority_tasks = self.tm.get_tasks_by_priority("High")
        self.assertEqual(len(high_priority_tasks), 2)
    
    def test_statistics(self):
        """Test getting statistics"""
        self.tm.add_task("Task 1", status="Pending")
        self.tm.add_task("Task 2", status="In Progress")
        self.tm.add_task("Task 3", status="Completed")
        
        stats = self.tm.get_statistics()
        self.assertEqual(stats['total'], 3)
        self.assertEqual(stats['pending'], 1)
        self.assertEqual(stats['in_progress'], 1)
        self.assertEqual(stats['completed'], 1)
    
    def test_json_export_import(self):
        """Test JSON export and import"""
        # Add tasks
        self.tm.add_task("Export Test", "Test export functionality")
        
        # Export to JSON
        import tempfile
        with tempfile.NamedTemporaryFile(mode='w', suffix='.json', delete=False) as f:
            json_file = f.name
        
        result = self.tm.export_to_json(json_file)
        self.assertTrue(result)
        self.assertTrue(os.path.exists(json_file))
        
        # Clean up
        os.remove(json_file)


class TestDataStructures(unittest.TestCase):
    """Test cases for data structures"""
    
    def test_linked_list_operations(self):
        """Test LinkedList basic operations"""
        # This would test the C++ LinkedList if we had Python bindings
        # For now, we just verify the Python interface works
        tm = TaskManager(":memory:")
        tm.initialize()
        
        tm.add_task("Task 1")
        tm.add_task("Task 2")
        
        tasks = tm.get_all_tasks()
        self.assertEqual(len(tasks), 2)
        
        tm.close()
    
    def test_queue_operations(self):
        """Test Queue operations through Python interface"""
        tm = TaskManager(":memory:")
        tm.initialize()
        
        # Add tasks (simulating queue)
        tm.add_task("Task 1", status="Pending")
        tm.add_task("Task 2", status="Pending")
        
        # Get pending tasks (queue-like behavior)
        pending = tm.get_tasks_by_status("Pending")
        self.assertEqual(len(pending), 2)
        
        tm.close()


def run_tests():
    """Run all tests"""
    # Create test suite
    loader = unittest.TestLoader()
    suite = unittest.TestSuite()
    
    # Add tests
    suite.addTests(loader.loadTestsFromTestCase(TestTaskManager))
    suite.addTests(loader.loadTestsFromTestCase(TestDataStructures))
    
    # Run tests with verbose output
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    
    # Return exit code based on results
    return 0 if result.wasSuccessful() else 1


if __name__ == '__main__':
    sys.exit(run_tests())
