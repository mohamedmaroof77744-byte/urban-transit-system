#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class Node {
public:
    T element;
    Node<T>* next;
    Node<T>* prev;

    Node() {
        next = nullptr;
        prev = nullptr;
    }

    Node(T element) {
        this->element = element;
        next = nullptr;
        prev = nullptr;
    }
};

template <typename T>
class DoublyLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    ~DoublyLinkedList() {
        clear();
    }

    bool isEmpty() const {
        return size == 0;
    }

    int count() const {
        return size;
    }

    void insertFirst(T new_data) {
        Node<T>* newNode = new Node<T>(new_data);
        if (head == nullptr) {
            newNode->next = nullptr;
            newNode->prev = nullptr;
            head = newNode;
            tail = newNode;
        } else {
            newNode->next = head;
            newNode->prev = nullptr;
            head->prev = newNode;
            head = newNode;
        }
        size++;
    }

    void append(T new_data) {
        Node<T>* newNode = new Node<T>(new_data);
        if (head == nullptr) {
            newNode->next = nullptr;
            newNode->prev = nullptr;
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            newNode->next = nullptr;
            tail = newNode;
        }
        size++;
    }

    void add(int index, T element) {
        if (index <= 0) {
            insertFirst(element);
        } else if (index >= size) {
            append(element);
        } else {
            Node<T>* current = head;
            for (int i = 1; i < index; i++) {
                current = current->next;
            }
            Node<T>* temp = current->next;
            Node<T>* newNode = new Node<T>(element);

            current->next = newNode;
            newNode->prev = current;
            newNode->next = temp;
            temp->prev = newNode;
            size++;
        }
    }

    T removeFirst() {
        if (size == 0) {
            throw runtime_error("List is empty. Nothing to remove.");
        }
        Node<T>* delptr = head;
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        size--;
        T element = delptr->element;
        delete delptr;
        return element;
    }

    T removeLast() {
        if (size == 0) {
            throw runtime_error("List is empty. Nothing to remove.");
        }
        if (size == 1) {
            return removeFirst();
        }
        Node<T>* delptr = tail;
        tail = tail->prev;
        tail->next = nullptr;
        size--;
        T element = delptr->element;
        delete delptr;
        return element;
    }

    T removeAt(int index) {
        if (index < 0 || index >= size) {
            throw runtime_error("Index out of range.");
        }
        if (index == 0) {
            return removeFirst();
        }
        if (index == size - 1) {
            return removeLast();
        }

        Node<T>* previous = head;
        for (int i = 1; i < index; i++) {
            previous = previous->next;
        }
        Node<T>* current = previous->next;
        previous->next = current->next;
        if (current->next != nullptr) {
            current->next->prev = previous;
        }
        size--;
        T element = current->element;
        delete current;
        return element;
    }

    bool search(const T& value) const {
        Node<T>* current = head;
        while (current != nullptr) {
            if (current->element == value) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void printForward() const {
        Node<T>* current = head;
        while (current != nullptr) {
            current->element.display();
            current = current->next;
        }
        if (head == nullptr) {
            cout << "List is empty." << endl;
        }
    }

    void printBackward() const {
        Node<T>* current = tail;
        while (current != nullptr) {
            current->element.display();
            current = current->prev;
        }
        if (tail == nullptr) {
            cout << "List is empty." << endl;
        }
    }

    void clear() {
        while (!isEmpty()) {
            removeFirst();
        }
    }
};