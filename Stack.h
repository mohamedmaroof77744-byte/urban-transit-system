#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class StackNode {
public:
    T data;
    StackNode<T>* next;

    StackNode(T val) {
        data = val;
        next = nullptr;
    }
};

template <typename T>
class Stack {
private:
    StackNode<T>* topPtr;
    int size;

public:
    Stack() {
        topPtr = nullptr;
        size = 0;
    }

    ~Stack() {
        clear();
    }

    bool isEmpty() const {
        return topPtr == nullptr;
    }

    int count() const {
        return size;
    }

    void push(T val) {
        StackNode<T>* newNode = new StackNode<T>(val);
        newNode->next = topPtr;
        topPtr = newNode;
        size++;
    }

    T pop() {
        if (isEmpty()) {
            throw runtime_error("Stack is empty");
        }
        StackNode<T>* temp = topPtr;
        T poppedData = temp->data;
        topPtr = topPtr->next;
        delete temp;
        size--;
        return poppedData;
    }

    T peek() const {
        if (isEmpty()) {
            throw runtime_error("Stack is empty.");
        }
        return topPtr->data;
    }

    bool search(const T& val) const {
        StackNode<T>* current = topPtr;
        while (current != nullptr) {
            if (current->data == val) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Stack is empty." << endl;
            return;
        }
        StackNode<T>* current = topPtr;
        while (current != nullptr) {
            current->data.display();
            current = current->next;
        }
    }

    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }
};