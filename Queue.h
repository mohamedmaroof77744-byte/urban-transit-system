#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class QueueNode {
public:
    T data;
    QueueNode<T>* next;

    QueueNode(T val) {
        data = val;
        next = nullptr;
    }
};

template <typename T>
class Queue {
private:
    QueueNode<T>* frontPtr;
    QueueNode<T>* rearPtr;
    int size;

public:
    Queue() {
        frontPtr = nullptr;
        rearPtr = nullptr;
        size = 0;
    }

    ~Queue() {
        clear();
    }

    bool isEmpty() const {
        return frontPtr == nullptr;
    }

    int count() const {
        return size;
    }

    void enqueue(T val) {
        QueueNode<T>* newNode = new QueueNode<T>(val);
        if (isEmpty()) {
            frontPtr = newNode;
            rearPtr = newNode;
        } else {
            rearPtr->next = newNode;
            rearPtr = newNode;
        }
        size++;
    }

    T dequeue() {
        if (isEmpty()) {
            throw runtime_error("Queue is empty");
        }
        QueueNode<T>* temp = frontPtr;
        T removedData = temp->data;
        frontPtr = frontPtr->next;
        if (frontPtr == nullptr) {
            rearPtr = nullptr;
        }
        delete temp;
        size--;
        return removedData;
    }

    T peek() const {
        if (isEmpty()) {
            throw runtime_error("Queue is empty.");
        }
        return frontPtr->data;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        QueueNode<T>* current = frontPtr;
        while (current != nullptr) {
            current->data.display();
            current = current->next;
        }
    }

    void clear() {
        while (!isEmpty()) {
            dequeue();
        }
    }
};