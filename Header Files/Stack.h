#ifndef STACK_H
#define STACK_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <iostream>

struct Point {
    int x, y;
    Point(int x, int y) : x(x), y(y) {}
};

class Stack {
private:
    struct Node {
        Point data;
        Node* next;
        Node(Point data) : data(data), next(nullptr) {}
    };

    Node* top;

public:
    Stack() : top(nullptr) {}

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(Point data) {
        Node* newNode = new Node(data);
        newNode->next = top;
        top = newNode;
    }

    Point pop() {
        if (isEmpty()) {
            throw std::runtime_error("Stack is empty");
        }
        Node* temp = top;
        Point data = temp->data;
        top = top->next;
        delete temp;
        return data;
    }

    bool isEmpty() const {
        return top == nullptr;
    }
};

#endif
