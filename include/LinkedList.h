#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Task.h"

/**
 * Node for LinkedList
 */
template <typename T>
struct Node {
    T data;
    Node* next;
    
    Node(const T& data) : data(data), next(nullptr) {}
};

/**
 * Linked List implementation for task storage
 */
template <typename T>
class LinkedList {
private:
    Node<T>* head;
    int size;
    
public:
    LinkedList() : head(nullptr), size(0) {}
    
    ~LinkedList() {
        clear();
    }
    
    /**
     * Add element to the front of the list
     */
    void push_front(const T& data) {
        Node<T>* new_node = new Node<T>(data);
        new_node->next = head;
        head = new_node;
        size++;
    }
    
    /**
     * Add element to the end of the list
     */
    void push_back(const T& data) {
        if (!head) {
            push_front(data);
            return;
        }
        
        Node<T>* current = head;
        while (current->next) {
            current = current->next;
        }
        
        Node<T>* new_node = new Node<T>(data);
        current->next = new_node;
        size++;
    }
    
    /**
     * Remove element by index
     */
    bool remove_at(int index) {
        if (index < 0 || index >= size || !head) return false;
        
        if (index == 0) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
            size--;
            return true;
        }
        
        Node<T>* current = head;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        
        Node<T>* temp = current->next;
        current->next = temp->next;
        delete temp;
        size--;
        return true;
    }
    
    /**
     * Get element by index
     */
    T* get_at(int index) {
        if (index < 0 || index >= size) return nullptr;
        
        Node<T>* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        
        return &current->data;
    }
    
    /**
     * Update element by index
     */
    bool update_at(int index, const T& data) {
        T* element = get_at(index);
        if (element) {
            *element = data;
            return true;
        }
        return false;
    }
    
    /**
     * Get list size
     */
    int get_size() const {
        return size;
    }
    
    /**
     * Check if list is empty
     */
    bool is_empty() const {
        return size == 0;
    }
    
    /**
     * Clear the list
     */
    void clear() {
        Node<T>* current = head;
        while (current) {
            Node<T>* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        size = 0;
    }
    
    /**
     * Get iterator to head (for traversal)
     */
    Node<T>* begin() const {
        return head;
    }
};

#endif
