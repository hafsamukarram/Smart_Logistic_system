
#ifndef STACK_HPP
#define STACK_HPP

#include <stdexcept>

template <typename T>
class Stack {
private:
    T* data;
    int capacity;
    int topIndex;

    void resize(int newCapacity) {
        T* newData = new T[newCapacity];
        for (int i = 0; i <= topIndex; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    Stack(int initialCapacity = 8) : capacity(initialCapacity), topIndex(-1) {
        data = new T[capacity];
    }

    ~Stack() {
        delete[] data;
    }

    void push(const T& element) {
        if (topIndex + 1 == capacity) {
            resize(capacity * 2);
        }
        data[++topIndex] = element;
    }

    T pop() {
        if (isEmpty()) {
            throw std::underflow_error("Stack Underflow: Attempted to pop from an empty stack.");
        }
        T item = data[topIndex--];
        if (topIndex > 0 && topIndex < capacity / 4 && capacity > 8) {
            resize(capacity / 2);
        }
        return item;
    }

    T peek() const {
        if (isEmpty()) {
            throw std::underflow_error("Stack is empty: Cannot peek top element.");
        }
        return data[topIndex];
    }

    bool isEmpty() const {
        return topIndex == -1;
    }

    int size() const {
        return topIndex + 1;
    }

    int getCapacity() const {
        return capacity;
    }
};

#endif