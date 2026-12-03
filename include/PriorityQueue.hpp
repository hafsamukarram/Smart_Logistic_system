#ifndef PRIORITYQUEUE_HPP
#define PRIORITYQUEUE_HPP

#include <stdexcept>

template <typename T>
struct PriorityItem {
    T data;
    int priority;

    bool operator<(const PriorityItem& other) const {
        return priority > other.priority;
    }
};

template <typename T>
class PriorityQueue {
private:
    PriorityItem<T>* heap;
    int capacity;
    int count;

    void resize(int newCapacity) {
        PriorityItem<T>* newHeap = new PriorityItem<T>[newCapacity];
        for (int i = 0; i < count; ++i) {
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
        capacity = newCapacity;
    }

    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[index] < heap[parent]) {
                PriorityItem<T> temp = heap[index];
                heap[index] = heap[parent];
                heap[parent] = temp;
                index = parent;
            } else {
                break;
            }
        }
    }

    void siftDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < count && heap[left] < heap[smallest]) {
                smallest = left;
            }
            if (right < count && heap[right] < heap[smallest]) {
                smallest = right;
            }

            if (smallest != index) {
                PriorityItem<T> temp = heap[index];
                heap[index] = heap[smallest];
                heap[smallest] = temp;
                index = smallest;
            } else {
                break;
            }
        }
    }

public:
    PriorityQueue(int initialCapacity = 8) : capacity(initialCapacity), count(0) {
        heap = new PriorityItem<T>[capacity];
    }

    ~PriorityQueue() {
        delete[] heap;
    }

    void insert(const T& element, int priority) {
        if (count == capacity) {
            resize(capacity * 2);
        }
        heap[count] = {element, priority};
        siftUp(count);
        count++;
    }

    T extractMin() {
        if (isEmpty()) {
            throw std::underflow_error("Priority Queue Underflow: Queue is empty.");
        }
        T topItem = heap[0].data;
        heap[0] = heap[count - 1];
        count--;
        if (count > 0) {
            siftDown(0);
        }
        return topItem;
    }

    T peekMin() const {
        if (isEmpty()) {
            throw std::underflow_error("Priority Queue is empty.");
        }
        return heap[0].data;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
};

#endif