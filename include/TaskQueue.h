#ifndef TASKQUEUE_H
#define TASKQUEUE_H

#include "Task.h"

/**
 * Queue Node
 */
struct QueueNode {
    Task data;
    QueueNode* next;
    
    QueueNode(const Task& data) : data(data), next(nullptr) {}
};

/**
 * Task Queue for processing tasks in FIFO order
 */
class TaskQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int size;
    
public:
    TaskQueue() : front(nullptr), rear(nullptr), size(0) {}
    
    ~TaskQueue() {
        clear();
    }
    
    /**
     * Add task to queue (enqueue)
     */
    void enqueue(const Task& task) {
        QueueNode* new_node = new QueueNode(task);
        
        if (is_empty()) {
            front = rear = new_node;
        } else {
            rear->next = new_node;
            rear = new_node;
        }
        size++;
    }
    
    /**
     * Remove task from queue (dequeue)
     */
    Task* dequeue() {
        if (is_empty()) return nullptr;
        
        QueueNode* temp = front;
        Task* data = new Task(temp->data);
        
        front = front->next;
        if (!front) rear = nullptr;
        
        delete temp;
        size--;
        return data;
    }
    
    /**
     * Peek at front task without removing
     */
    const Task* peek() const {
        if (is_empty()) return nullptr;
        return &front->data;
    }
    
    /**
     * Check if queue is empty
     */
    bool is_empty() const {
        return size == 0;
    }
    
    /**
     * Get queue size
     */
    int get_size() const {
        return size;
    }
    
    /**
     * Clear the queue
     */
    void clear() {
        while (front) {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        size = 0;
    }
};

#endif
