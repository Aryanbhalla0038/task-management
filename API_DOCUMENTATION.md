# API_DOCUMENTATION.md

## Task Management System - REST API Documentation

### Base URL
```
http://localhost:5000/api
```

### API Version
```
v1.0.0
```

## Error Handling

All API errors follow this format:
```json
{
    "error": "Error description"
}
```

Common HTTP Status Codes:
- `200 OK` - Request successful
- `201 Created` - Resource created successfully
- `400 Bad Request` - Invalid request parameters
- `404 Not Found` - Resource not found
- `500 Internal Server Error` - Server error

## Authentication

Currently, this API does not require authentication. Future versions may include:
- API key authentication
- JWT token-based authentication
- OAuth2 integration

## Rate Limiting

No rate limiting is currently implemented. Future versions may include:
- Request rate limiting
- Concurrent connection limits

---

## Endpoints

### 1. Health Check

**Endpoint**: `GET /health`

**Description**: Check if the API server is running

**Response**:
```json
{
    "status": "OK",
    "message": "Task Management System API"
}
```

**Example**:
```bash
curl http://localhost:5000/api/health
```

---

### 2. Get All Tasks

**Endpoint**: `GET /tasks`

**Description**: Retrieve all tasks with optional filtering

**Query Parameters**:
- `status` (optional): Filter by status (Pending, In Progress, Completed)
- `priority` (optional): Filter by priority (Low, Medium, High)

**Response**:
```json
[
    {
        "id": 1,
        "title": "Complete project",
        "description": "Finish project report",
        "priority": "High",
        "status": "Pending",
        "created_at": "2026-04-05 10:00:00",
        "due_date": "2026-04-15"
    }
]
```

**Examples**:
```bash
# Get all tasks
curl http://localhost:5000/api/tasks

# Filter by status
curl "http://localhost:5000/api/tasks?status=Pending"

# Filter by priority
curl "http://localhost:5000/api/tasks?priority=High"
```

---

### 3. Get Task by ID

**Endpoint**: `GET /tasks/<id>`

**Description**: Retrieve a specific task by ID

**Path Parameters**:
- `id` (required): Task ID (integer)

**Response**:
```json
{
    "id": 1,
    "title": "Complete project",
    "description": "Finish project report",
    "priority": "High",
    "status": "Pending",
    "created_at": "2026-04-05 10:00:00",
    "due_date": "2026-04-15"
}
```

**Example**:
```bash
curl http://localhost:5000/api/tasks/1
```

**Error Response** (404):
```json
{
    "error": "Task not found"
}
```

---

### 4. Create Task

**Endpoint**: `POST /tasks`

**Description**: Create a new task

**Request Body**:
```json
{
    "title": "Task title",
    "description": "Task description (optional)",
    "priority": "High / Medium / Low (optional, default: Medium)",
    "due_date": "YYYY-MM-DD (optional)"
}
```

**Required Fields**:
- `title` - Task title string

**Optional Fields**:
- `description` - Task description string
- `priority` - Priority level (Low, Medium, High)
- `due_date` - Due date in YYYY-MM-DD format

**Response** (201 Created):
```json
{
    "message": "Task created successfully"
}
```

**Example**:
```bash
curl -X POST http://localhost:5000/api/tasks \
  -H "Content-Type: application/json" \
  -d '{
    "title": "New Task",
    "description": "Task description",
    "priority": "High",
    "due_date": "2026-04-15"
  }'
```

**Error Response** (400):
```json
{
    "error": "Missing required fields"
}
```

---

### 5. Update Task

**Endpoint**: `PUT /tasks/<id>`

**Description**: Update an existing task

**Path Parameters**:
- `id` (required): Task ID (integer)

**Request Body**:
```json
{
    "title": "Updated title (optional)",
    "description": "Updated description (optional)",
    "priority": "High / Medium / Low (optional)",
    "status": "Pending / In Progress / Completed (optional)",
    "due_date": "YYYY-MM-DD (optional)"
}
```

**Response** (200 OK):
```json
{
    "message": "Task updated successfully"
}
```

**Example**:
```bash
curl -X PUT http://localhost:5000/api/tasks/1 \
  -H "Content-Type: application/json" \
  -d '{
    "title": "Updated Title",
    "status": "In Progress",
    "priority": "Medium"
  }'
```

**Error Response** (500):
```json
{
    "error": "Failed to update task"
}
```

---

### 6. Update Task Status (Partial Update)

**Endpoint**: `PATCH /tasks/<id>/status`

**Description**: Update only the task status

**Path Parameters**:
- `id` (required): Task ID (integer)

**Request Body**:
```json
{
    "status": "Pending / In Progress / Completed"
}
```

**Response** (200 OK):
```json
{
    "message": "Task status updated successfully"
}
```

**Example**:
```bash
curl -X PATCH http://localhost:5000/api/tasks/1/status \
  -H "Content-Type: application/json" \
  -d '{
    "status": "Completed"
  }'
```

**Valid Status Values**:
- `Pending` - Task is pending
- `In Progress` - Task is currently being worked on
- `Completed` - Task has been completed

---

### 7. Delete Task

**Endpoint**: `DELETE /tasks/<id>`

**Description**: Delete a task

**Path Parameters**:
- `id` (required): Task ID (integer)

**Response** (200 OK):
```json
{
    "message": "Task deleted successfully"
}
```

**Example**:
```bash
curl -X DELETE http://localhost:5000/api/tasks/1
```

**Error Response** (500):
```json
{
    "error": "Failed to delete task"
}
```

---

### 8. Get Statistics

**Endpoint**: `GET /statistics`

**Description**: Get overall task statistics

**Response**:
```json
{
    "total": 10,
    "pending": 5,
    "in_progress": 3,
    "completed": 2
}
```

**Example**:
```bash
curl http://localhost:5000/api/statistics
```

---

## Data Models

### Task Object

```json
{
    "id": "integer - Unique task identifier",
    "title": "string - Task title (required)",
    "description": "string - Task description",
    "priority": "string - Low, Medium, or High",
    "status": "string - Pending, In Progress, or Completed",
    "created_at": "string - ISO 8601 timestamp of task creation",
    "due_date": "string - YYYY-MM-DD format (optional)"
}
```

### Statistics Object

```json
{
    "total": "integer - Total number of tasks",
    "pending": "integer - Number of pending tasks",
    "in_progress": "integer - Number of in-progress tasks",
    "completed": "integer - Number of completed tasks"
}
```

---

## Common Use Cases

### Use Case 1: Get all pending tasks

```bash
curl "http://localhost:5000/api/tasks?status=Pending"
```

### Use Case 2: Create and mark task as in progress

```bash
# Create task
curl -X POST http://localhost:5000/api/tasks \
  -H "Content-Type: application/json" \
  -d '{"title":"My Task","priority":"High"}'

# Update status (assuming ID is 1)
curl -X PATCH http://localhost:5000/api/tasks/1/status \
  -H "Content-Type: application/json" \
  -d '{"status":"In Progress"}'
```

### Use Case 3: Get high-priority tasks

```bash
curl "http://localhost:5000/api/tasks?priority=High"
```

### Use Case 4: Complete multiple tasks

```bash
# For each task (IDs 1-5)
for id in {1..5}; do
  curl -X PATCH http://localhost:5000/api/tasks/$id/status \
    -H "Content-Type: application/json" \
    -d '{"status":"Completed"}'
done
```

---

## Testing with cURL

### Create some test tasks

```bash
curl -X POST http://localhost:5000/api/tasks \
  -H "Content-Type: application/json" \
  -d '{"title":"Bug Fix","priority":"High","due_date":"2026-04-10"}'

curl -X POST http://localhost:5000/api/tasks \
  -H "Content-Type: application/json" \
  -d '{"title":"Documentation","priority":"Low","due_date":"2026-04-20"}'
```

### Test filtering

```bash
# Get all pending
curl "http://localhost:5000/api/tasks?status=Pending"

# Get high priority
curl "http://localhost:5000/api/tasks?priority=High"
```

### Test CRUD operations

```bash
# Get all tasks
curl http://localhost:5000/api/tasks

# Get specific task
curl http://localhost:5000/api/tasks/1

# Update task
curl -X PUT http://localhost:5000/api/tasks/1 \
  -H "Content-Type: application/json" \
  -d '{"title":"Updated Title"}'

# Delete task
curl -X DELETE http://localhost:5000/api/tasks/1
```

---

## WebSocket Support (Future)

Planned for future versions:
- Real-time task updates
- Live collaboration features
- Push notifications for task changes

---

## Changelog

### v1.0.0 (Current)
- Initial API release
- Basic CRUD operations
- Task filtering and statistics
- REST endpoints

### Planned Features
- WebSocket support
- Advanced search
- Task categories
- User authentication
- Task comments and history
- Batch operations

---

## Support

For API issues or questions:
1. Check this documentation
2. Review example code
3. Check error messages
4. Open an issue on GitHub

---

**Last Updated**: April 5, 2026
