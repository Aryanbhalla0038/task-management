# Task Management System

A comprehensive task management application built with C++ backend, Python interface, and SQLite database. Features include task management with priority levels, status tracking, queue processing, and RESTful API.

## Features

- ✅ **C++ Backend**: High-performance backend using object-oriented design
- ✅ **Data Structures**: Implemented LinkedList and Queue for efficient task processing
- ✅ **SQLite Database**: Persistent storage with CRUD operations
- ✅ **Python Interface**: User-friendly Python interface for task management
- ✅ **REST API**: Flask-based REST API for web integration
- ✅ **Task Management**: Create, read, update, delete tasks
- ✅ **Status Tracking**: Pending, In Progress, Completed
- ✅ **Priority Levels**: Low, Medium, High
- ✅ **Filtering**: Filter tasks by status or priority
- ✅ **Statistics**: View task statistics and summaries
- ✅ **JSON Export/Import**: Export and import tasks in JSON format

## Project Structure

```
task-management/
├── include/                 # C++ header files
│   ├── Task.h              # Task data structure
│   ├── LinkedList.h        # LinkedList template implementation
│   ├── TaskQueue.h         # Queue implementation
│   └── Database.h          # Database interface
├── src/                    # C++ source files
│   ├── Database.cpp        # Database implementation
│   └── main.cpp            # C++ backend main
├── python/                 # Python modules
│   ├── task_manager.py     # Python task manager interface
│   ├── app.py              # Flask REST API
│   └── requirements.txt    # Python dependencies
├── build/                  # Build output directory
├── CMakeLists.txt          # CMake build configuration
├── Makefile                # Make build configuration
├── .gitignore              # Git ignore file
├── LICENSE                 # Project license
└── README.md               # This file
```

## Technology Stack

- **Backend**: C++17
- **Database**: SQLite3
- **Frontend/Interface**: Python 3.7+
- **API**: Flask
- **Build System**: CMake & Make

## Requirements

### System Requirements
- C++17 compatible compiler (g++, clang, MSVC)
- Python 3.7 or higher
- SQLite3

### Installation

#### Windows (MSVC)
```bash
# Install SQLite3
# Download from: https://www.sqlite.org/download.html

# Install Python dependencies
cd python
pip install -r requirements.txt
```

#### Linux (Ubuntu/Debian)
```bash
# Install dependencies
sudo apt-get install build-essential cmake sqlite3 libsqlite3-dev python3-dev

# Install Python dependencies
cd python
pip install -r requirements.txt
```

#### macOS
```bash
# Install dependencies using Homebrew
brew install cmake sqlite3

# Install Python dependencies
cd python
pip install -r requirements.txt
```

## Building the Project

### Using CMake (Recommended)

```bash
# Create build directory
mkdir build_cmake
cd build_cmake

# Configure and build
cmake ..
cmake --build .

# Run
./task_manager
```

### Using Make

```bash
# Build
make

# Run
make run

# Clean
make clean
```

### Using g++ directly

```bash
g++ -std=c++17 -Iinclude src/Database.cpp src/main.cpp -o build/task_manager -lsqlite3
./build/task_manager
```

## Usage

### C++ Backend

```bash
# Build and run C++ backend
./build/task_manager
```

The C++ backend will:
1. Initialize the SQLite database
2. Create sample tasks
3. Perform CRUD operations
4. Display task statistics

### Python Interface

```bash
# Run Python task manager directly
python python/task_manager.py
```

Example code:
```python
from python.task_manager import TaskManager

tm = TaskManager()
tm.initialize()

# Add a task
tm.add_task("Complete project", "Finish the project report", "High", "2026-04-15")

# List all tasks
tm.list_all_tasks()

# Update task status
tm.update_task_status(1, "In Progress")

# Get statistics
tm.show_statistics()

# Export to JSON
tm.export_to_json()

tm.close()
```

### REST API

```bash
# Install Flask
pip install flask

# Run Flask server
python python/app.py
```

Server runs on `http://localhost:5000`

#### API Endpoints

**Get all tasks**
```bash
GET /api/tasks
```

**Get task by ID**
```bash
GET /api/tasks/<id>
```

**Get tasks by status**
```bash
GET /api/tasks?status=Pending
```

**Get tasks by priority**
```bash
GET /api/tasks?priority=High
```

**Create task**
```bash
POST /api/tasks
Content-Type: application/json

{
    "title": "Task Title",
    "description": "Task Description",
    "priority": "High",
    "due_date": "2026-04-15"
}
```

**Update task**
```bash
PUT /api/tasks/<id>
Content-Type: application/json

{
    "title": "Updated Title",
    "status": "In Progress",
    "priority": "Medium"
}
```

**Update task status**
```bash
PATCH /api/tasks/<id>/status
Content-Type: application/json

{
    "status": "Completed"
}
```

**Delete task**
```bash
DELETE /api/tasks/<id>
```

**Get statistics**
```bash
GET /api/statistics
```

**Health check**
```bash
GET /api/health
```

### Example cURL Commands

```bash
# Get all tasks
curl http://localhost:5000/api/tasks

# Create task
curl -X POST http://localhost:5000/api/tasks \
  -H "Content-Type: application/json" \
  -d '{"title":"My Task","priority":"High"}'

# Update task status
curl -X PATCH http://localhost:5000/api/tasks/1/status \
  -H "Content-Type: application/json" \
  -d '{"status":"Completed"}'

# Delete task
curl -X DELETE http://localhost:5000/api/tasks/1

# Get statistics
curl http://localhost:5000/api/statistics
```

## Data Structures

### LinkedList
- Template-based generic LinkedList implementation
- Supports insertion, deletion, update, and traversal
- Efficient O(1) head operations, O(n) search

### TaskQueue
- FIFO queue implementation for task processing
- Enqueue and dequeue operations
- Peek without removal
- Size tracking

### Database
- SQLite3 integration
- CRUD operations on tasks
- Filtering by status and priority
- Transaction support

## Database Schema

```sql
CREATE TABLE tasks (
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
```

## Performance Characteristics

- **LinkedList**: O(1) push_front, O(n) push_back, O(n) get, O(1) pop
- **Queue**: O(1) enqueue, O(1) dequeue, O(1) peek
- **Database**: Indexed by ID for O(log n) lookups

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit changes (`git commit -m 'Add amazing feature'`)
4. Push to branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## Coding Standards

- Use meaningful variable names
- Add comments for complex logic
- Follow RAII principles in C++
- Use proper error handling
- Write modular, testable code

## Common Issues

### SQLite3 not found (Linux)
```bash
sudo apt-get install libsqlite3-dev
```

### Python import error
```bash
# Ensure python directory is in PYTHONPATH
export PYTHONPATH="${PYTHONPATH}:$(pwd)/python"
```

### CMake not found
```bash
sudo apt-get install cmake  # Linux
brew install cmake          # macOS
```

## Future Enhancements

- [ ] Add user authentication
- [ ] Implement task categories/tags
- [ ] Add due date reminders
- [ ] Task collaboration features
- [ ] Mobile app interface
- [ ] Advanced search and filtering
- [ ] Task history tracking
- [ ] Performance optimization

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Author

Created as a comprehensive project demonstrating:
- C++ backend development
- Data structures implementation
- SQLite database integration
- Python interface development
- REST API design

## Support

For issues and questions, please open an issue on GitHub or contact the development team.

---

**Last Updated**: April 5, 2026
