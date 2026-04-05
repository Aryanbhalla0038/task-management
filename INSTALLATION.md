# INSTALLATION.md - Task Management System

## Quick Start Guide

### Prerequisites Check

Before installation, ensure you have:
- C++17 compatible compiler
- Python 3.7+
- SQLite3
- Git
- CMake or Make

### Windows Setup

#### Option 1: With MSVC (Visual Studio)

1. **Install Visual Studio 2019 or later**
   - Include C++ development tools and CMake

2. **Install SQLite3**
   ```bash
   # Using chocolatey
   choco install sqlite
   
   # Or download from https://www.sqlite.org/download.html
   ```

3. **Clone/download the project**
   ```bash
   git clone <repository-url>
   cd task-management
   ```

4. **Build C++ Backend**
   ```bash
   mkdir build
   cd build
   cmake .. -G "Visual Studio 16 2019"
   cmake --build . --config Release
   ```

5. **Setup Python Environment**
   ```bash
   cd ../python
   python -m venv venv
   venv\Scripts\activate
   pip install -r requirements.txt
   ```

#### Option 2: With MinGW/Git Bash

1. **Install Required Tools**
   ```bash
   # Download and install:
   # - MinGW-w64 (https://www.mingw-w64.org/)
   # - SQLite3 (https://www.sqlite.org/)
   # - CMake (https://cmake.org/)
   ```

2. **Setup Project**
   ```bash
   git clone <repository-url>
   cd task-management
   make
   cd python
   pip install -r requirements.txt
   ```

### Linux Setup (Ubuntu/Debian)

1. **Install Dependencies**
   ```bash
   sudo apt-get update
   sudo apt-get install -y \
       build-essential \
       cmake \
       sqlite3 \
       libsqlite3-dev \
       python3-dev \
       python3-pip \
       git
   ```

2. **Clone Project**
   ```bash
   git clone <repository-url>
   cd task-management
   ```

3. **Build C++ Backend**
   ```bash
   make
   # Or using CMake
   mkdir build_cmake
   cd build_cmake
   cmake ..
   cmake --build .
   ```

4. **Setup Python**
   ```bash
   cd python
   python3 -m venv venv
   source venv/bin/activate
   pip install -r requirements.txt
   ```

### macOS Setup

1. **Install Dependencies with Homebrew**
   ```bash
   brew update
   brew install cmake sqlite3 python3
   ```

2. **Clone Project**
   ```bash
   git clone <repository-url>
   cd task-management
   ```

3. **Build C++ Backend**
   ```bash
   make
   # Or using CMake
   mkdir build_cmake
   cd build_cmake
   cmake ..
   cmake --build .
   ```

4. **Setup Python**
   ```bash
   cd python
   python3 -m venv venv
   source venv/bin/activate
   pip install -r requirements.txt
   ```

## Compilation Instructions

### Using Make (All Platforms)

```bash
# Build the project
make

# Build and run
make run

# Clean build artifacts
make clean

# Show help
make help
```

### Using CMake (Recommended)

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
cmake --build .

# Or on Unix-like systems
make

# Run the executable
./task_manager
```

### Using g++ Directly

```bash
g++ -std=c++17 -Iinclude src/Database.cpp src/main.cpp -o build/task_manager -lsqlite3
./build/task_manager
```

## Running the Application

### C++ Backend

```bash
# After building
./build/task_manager
```

Expected output:
- Database initialization confirmation
- Sample tasks creation
- Task operations demonstration
- Statistics display

### Python Interface

```bash
# Navigate to python directory
cd python

# Activate virtual environment (if using venv)
# Linux/macOS
source venv/bin/activate
# Windows
venv\Scripts\activate

# Run the task manager
python task_manager.py
```

### Running REST API

```bash
# Navigate to python directory
cd python

# Activate virtual environment
source venv/bin/activate  # On Linux/macOS
# or
venv\Scripts\activate     # On Windows

# Start Flask server
python app.py

# Server will be available at http://localhost:5000
```

## Troubleshooting

### Issue: SQLite3 not found

**Linux Solution:**
```bash
sudo apt-get install libsqlite3-dev
# Rebuild project
make clean && make
```

**macOS Solution:**
```bash
brew install sqlite3
# Rebuild project
make clean && make
```

**Windows Solution:**
- Download SQLite3 from https://www.sqlite.org/download.html
- Add to PATH or specify in CMakeLists.txt

### Issue: Python module not found

```bash
# Ensure you're in the correct directory
export PYTHONPATH="${PYTHONPATH}:$(pwd)"

# Or on Windows
set PYTHONPATH=%PYTHONPATH%;%cd%
```

### Issue: CMake not installed

```bash
# Linux
sudo apt-get install cmake

# macOS
brew install cmake

# Windows (using chocolatey)
choco install cmake
```

### Issue: C++17 compiler not available

- **Windows**: Ensure Visual Studio 2017 or later is installed
- **Linux**: Update gcc/clang
  ```bash
  sudo apt-get install g++-9  # Or later version
  ```
- **macOS**: Update Xcode command line tools
  ```bash
  xcode-select --install
  ```

## Verification

After installation, verify everything works:

### 1. C++ Build Verification

```bash
# Build and run
make run

# Should output:
# Database initialized successfully!
# Task added successfully!
# etc.
```

### 2. Python Module Verification

```bash
python3 -c "from python.task_manager import TaskManager; print('✓ Python module OK')"
```

### 3. Database Verification

```bash
# Check if database file exists
ls -la tasks.db  # On Linux/macOS
dir tasks.db     # On Windows

# Or query with sqlite3
sqlite3 tasks.db ".tables"
```

### 4. API Verification

```bash
# Start API
python python/app.py

# In another terminal, test health endpoint
curl http://localhost:5000/api/health

# Should return: {"status": "OK", "message": "Task Management System API"}
```

## Next Steps

After successful installation:

1. **Explore the Code**: Read through the C++ headers and implementations
2. **Run Examples**: Use the Python interface to create and manage tasks
3. **API Testing**: Make REST API calls to understand the endpoints
4. **Customize**: Modify the code for your specific needs
5. **Contribute**: Submit improvements back to the project

## Getting Help

- Check the main [README.md](README.md) for usage examples
- Review code comments for implementation details
- Check GitHub issues for common problems
- Create a new issue for bugs or questions

## Additional Resources

- [SQLite Documentation](https://www.sqlite.org/docs.html)
- [C++ Reference](https://en.cppreference.com/)
- [Python Documentation](https://docs.python.org/3/)
- [Flask Documentation](https://flask.palletsprojects.com/)

---

**Last Updated**: April 5, 2026
