# DEVELOPMENT.md - Contributing Guide

## Development Setup

### Prerequisites

- Git
- C++17 compiler (GCC, Clang, or MSVC)
- CMake 3.10+
- Python 3.7+
- SQLite3 development libraries

### Local Development Environment

#### 1. Clone the Repository

```bash
git clone https://github.com/yourusername/task-management.git
cd task-management
```

#### 2. Set Up Python Virtual Environment

```bash
cd python
python -m venv venv

# On Linux/macOS
source venv/bin/activate

# On Windows
venv\Scripts\activate

pip install -r requirements.txt
pip install pytest pytest-cov  # For testing
```

#### 3. Build C++ Backend

```bash
# Using Make
make

# Or using CMake
mkdir build
cd build
cmake ..
cmake --build .
cd ..
```

---

## Project Structure

```
task-management/
├── include/                 # C++ header files
│   ├── Task.h              # Task data structure
│   ├── LinkedList.h        # Generic LinkedList template
│   ├── TaskQueue.h         # FIFO Queue implementation
│   └── Database.h          # SQLite database interface
├── src/                    # C++ implementation files
│   ├── Database.cpp        # Database implementation
│   └── main.cpp            # C++ backend main entry point
├── python/                 # Python modules
│   ├── task_manager.py     # Core Python task manager
│   ├── app.py              # Flask REST API
│   ├── config.py           # Configuration management
│   ├── test_task_manager.py # Unit tests
│   └── requirements.txt    # Python dependencies
├── docs/                   # Documentation (planned)
├── tests/                  # Additional test files (planned)
├── CMakeLists.txt          # CMake build configuration
├── Makefile                # Make build configuration
├── README.md               # Main documentation
├── INSTALLATION.md         # Installation guide
├── API_DOCUMENTATION.md    # API reference
└── LICENSE                 # MIT License
```

---

## Code Style and Standards

### C++ Guidelines

1. **Naming Conventions**
   - Classes: `PascalCase` (e.g., `TaskManager`, `Database`)
   - Functions: `snake_case` (e.g., `get_task()`, `create_task()`)
   - Constants: `UPPER_SNAKE_CASE` (e.g., `MAX_TASKS`)
   - Member variables: private with `_` prefix or underscore suffix

2. **Code Organization**
   ```cpp
   // Include guards at top
   #ifndef CLASS_NAME_H
   #define CLASS_NAME_H
   
   // Includes
   #include <string>
   
   // Forward declarations if needed
   
   // Class/struct definition
   class MyClass {
   private:
       int member_var;
   public:
       void my_method();
   };
   
   #endif
   ```

3. **Comments**
   - Use clear, descriptive comments
   - Document complex algorithms with comments
   - Use Doxygen-style comments for public APIs:
   ```cpp
   /**
    * Brief description
    * 
    * @param param1 Description of param1
    * @return Description of return value
    */
   int my_function(int param1);
   ```

4. **Error Handling**
   ```cpp
   // Prefer returning bool or error codes
   bool execute_operation() {
       if (precondition_failed) {
           std::cerr << "Error: description" << std::endl;
           return false;
       }
       // ... operation ...
       return true;
   }
   ```

### Python Guidelines

1. **Naming Conventions**
   - Classes: `PascalCase` (e.g., `TaskManager`)
   - Functions/methods: `snake_case` (e.g., `get_all_tasks()`)
   - Constants: `UPPER_SNAKE_CASE` (e.g., `MAX_TASKS`)
   - Private methods: `_private_method()`

2. **PEP 8 Compliance**
   ```bash
   # Install and use pylint
   pip install pylint
   pylint python/task_manager.py
   ```

3. **Docstrings**
   ```python
   def my_function(param1: str) -> bool:
       """
       Brief description of the function.
       
       Args:
           param1: Description of param1
       
       Returns:
           Description of return value
       
       Raises:
           ValueError: When something is invalid
       """
       pass
   ```

4. **Type Hints**
   ```python
   from typing import List, Dict, Optional
   
   def get_tasks(status: Optional[str] = None) -> List[Dict]:
       """Get tasks filtered by status"""
       pass
   ```

---

## Testing

### Running Tests

#### Python Tests

```bash
cd python

# Run all tests
python -m pytest test_task_manager.py -v

# Run with coverage
python -m pytest test_task_manager.py --cov=. --cov-report=html

# Run specific test
python -m pytest test_task_manager.py::TestTaskManager::test_task_creation -v
```

#### C++ Testing (Manual)

```bash
# Build and run C++ backend
./build/task_manager
```

### Writing Tests

#### Python Test Example

```python
import unittest
from task_manager import TaskManager

class TestMyFeature(unittest.TestCase):
    def setUp(self):
        """Set up test fixtures"""
        self.tm = TaskManager(":memory:")
        self.tm.initialize()
    
    def tearDown(self):
        """Clean up after tests"""
        self.tm.close()
    
    def test_my_feature(self):
        """Test description"""
        result = self.tm.my_method()
        self.assertTrue(result)
```

#### C++ Test Example

```cpp
#include <cassert>
#include "../include/LinkedList.h"

void test_linked_list() {
    LinkedList<int> list;
    
    list.push_back(1);
    list.push_back(2);
    
    assert(list.get_size() == 2);
    assert(*list.get_at(0) == 1);
    
    std::cout << "LinkedList tests passed!" << std::endl;
}
```

---

## Git Workflow

### Branch Naming

- Feature: `feature/description` (e.g., `feature/add-categories`)
- Bug fix: `bugfix/description` (e.g., `bugfix/fix-null-pointer`)
- Documentation: `docs/description`
- Hotfix: `hotfix/description`

### Commit Messages

Follow conventional commits:

```
feat: add new feature
fix: resolve bug or issue
docs: update documentation
style: code style changes
refactor: restructure code
perf: performance improvements
test: add or update tests
chore: maintenance tasks
```

Example:
```bash
git commit -m "feat: add task category filtering"
git commit -m "fix: prevent null pointer in database close"
git commit -m "docs: update API documentation"
```

### Making a Pull Request

1. Create a feature branch
2. Make your changes
3. Write/update tests
4. Update documentation
5. Push to your fork
6. Open a PR with clear description

---

## Common Development Tasks

### Adding a New API Endpoint

1. **Define in Python**:
   ```python
   @app.route('/api/new_endpoint', methods=['GET', 'POST'])
   def new_endpoint():
       # Implementation
       return jsonify(result), 200
   ```

2. **Update API documentation** in `API_DOCUMENTATION.md`

3. **Add tests** in `python/test_task_manager.py`

4. **Test with cURL**:
   ```bash
   curl http://localhost:5000/api/new_endpoint
   ```

### Adding a New C++ Feature

1. **Add header** in `include/`
2. **Implement** in `src/`
3. **Update main.cpp** to test features
4. **Rebuild and test**:
   ```bash
   make clean && make run
   ```

### Database Schema Changes

1. Update table structure in `Database::init()`
2. Add migration documentation
3. Update Python `task_manager.py` if needed
4. Test with both C++ and Python interfaces

---

## Debugging

### Python Debugging

```bash
# Using print statements
print(f"Debug: {variable}")

# Using pdb (Python debugger)
import pdb; pdb.set_trace()

# Using logging
import logging
logging.debug("Debug message")
```

### C++ Debugging

```bash
# Compile with debug symbols
g++ -g -std=c++17 -Iinclude src/Database.cpp src/main.cpp -o build/task_manager -lsqlite3

# Use gdb
gdb ./build/task_manager
(gdb) run
(gdb) break main
(gdb) next
```

### Database Debugging

```bash
# Open database directly
sqlite3 tasks.db

# List tables
.tables

# View schema
.schema tasks

# Query data
SELECT * FROM tasks;
```

---

## Performance Considerations

### Optimization Tips

- **LinkedList**: Use `push_front()` for O(1) insertion at head
- **Queue**: Implement as circular array for production
- **Database**: Add indexes on frequently queried columns
- **Python**: Use list comprehensions instead of loops
- **API**: Implement pagination for large result sets

### Profiling

```bash
# Python profiling
python -m cProfile -s cumulative python/app.py

# C++ profiling with gprof
g++ -pg ... 
gprof ./task_manager gmon.out
```

---

## Documentation

### Code Documentation

All public APIs should have:
- Docstrings/comments explaining purpose
- Parameter descriptions
- Return value descriptions
- Example usage where appropriate

### README Updates

Update README.md when:
- Adding new features
- Changing build process
- Adding new dependencies
- Significant architectural changes

### Changelog

Maintain changes in `CHANGELOG.md` (create if needed):
```markdown
## [1.1.0] - 2026-04-10
### Added
- New feature description

### Fixed
- Bug fix description
```

---

## Release Process

1. Update version numbers
2. Update CHANGELOG.md
3. Run full test suite
4. Create release branch
5. Tag release: `git tag v1.0.0`
6. Push to GitHub: `git push origin --tags`
7. Create GitHub release with notes

---

## Troubleshooting Development Issues

### Issue: Python module not found

```bash
export PYTHONPATH="${PYTHONPATH}:$(pwd)"
```

### Issue: CMake not re-detected changes

```bash
rm -rf build
mkdir build
cd build
cmake ..
cmake --build .
```

### Issue: SQLite connection failed

```bash
# Check SQLite3 installation
sqlite3 --version

# Verify library path
ldconfig -p | grep sqlite3
```

---

## Resources

- [C++ Reference](https://en.cppreference.com/)
- [Python Docs](https://docs.python.org/3/)
- [SQLite Documentation](https://www.sqlite.org/docs.html)
- [Flask Documentation](https://flask.palletsprojects.com/)
- [Git Documentation](https://git-scm.com/doc)

---

## Questions or Issues?

1. Check existing issues on GitHub
2. Review code comments and documentation
3. Ask in GitHub discussions
4. Reach out to project maintainers

---

**Last Updated**: April 5, 2026
