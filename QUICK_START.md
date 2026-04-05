QUICK_START.md - Get Running in 5 Minutes!

## Windows Quick Start

```bash
# 1. Install dependencies (if not already installed)
# Download SQLite3: https://www.sqlite.org/download.html
# Have Python 3.7+ installed

# 2. Build C++ Backend
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build .
cd ..

# 3. Setup Python
cd python
pip install -r requirements.txt

# 4. Run Flask API
python app.py

# 5. API ready at http://localhost:5000
```

## Linux Quick Start

```bash
# 1. Install dependencies
sudo apt-get update
sudo apt-get install build-essential cmake sqlite3 libsqlite3-dev python3-dev python3-pip

# 2. Build C++ Backend
make

# 3. Setup Python
cd python
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt

# 4. Run Flask API
python3 app.py

# 5. API ready at http://localhost:5000
```

## macOS Quick Start

```bash
# 1. Install dependencies
brew install cmake sqlite3 python3

# 2. Build C++ Backend
make

# 3. Setup Python
cd python
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt

# 4. Run Flask API
python3 app.py

# 5. API ready at http://localhost:5000
```

## Test the API

Open another terminal:

```bash
# Create a task
curl -X POST http://localhost:5000/api/tasks \
  -H "Content-Type: application/json" \
  -d '{"title":"My First Task","priority":"High"}'

# Get all tasks
curl http://localhost:5000/api/tasks

# Get statistics
curl http://localhost:5000/api/statistics
```

## Run Python Directly

```bash
cd python
python task_manager.py
```

## Run C++ Backend

```bash
./build/task_manager
```

## Run Tests

```bash
cd python
python -m pytest test_task_manager.py -v
```

Done! 🎉
