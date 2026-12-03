#ifndef LINKEDLIST_HPP
#define LINKEDLIST_HPP

#include <functional>

template <typename T>
struct Node {
    T data;
    Node* next;
    Node(const T& val) : data(val), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;

public:
    LinkedList() : head(nullptr), tail(nullptr), size(0) {}
    ~LinkedList() { clear(); }

    void append(const T& val) {
        Node<T>* newNode = new Node<T>(val);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    void clear() {
        Node<T>* current = head;
        while (current) {
            Node<T>* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = tail = nullptr;
        size = 0;
    }

    // CONST TRAVERSE FUNCTION
    void traverse(std::function<void(const T&)> func) const {
        Node<T>* current = head;
        while (current) {
            func(current->data);
            current = current->next;
        }
    }

    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }
    Node<T>* getHead() const { return head; }
};

#endif