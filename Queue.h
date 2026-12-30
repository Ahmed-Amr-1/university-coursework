// by team contributor
#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>
using namespace std;

// Generic FIFO queue (linked list). It is a template, so its code must be
// visible wherever it is used: the implementation lives in Queue.tpp, which
// is included at the bottom of this header (Queue.tpp is NOT compiled alone).
template <class T>
class Queue
{
private:
    struct Node
    {
        T data;
        Node* next;
    };
    Node* front;
    Node* rear;
    int count;

public:
    Queue();
    ~Queue();
    bool isEmpty() const;
    int getCount() const;
    void enqueue(T item);
    T dequeue();
    T peek() const;
    void print() const;
};

#include "Queue.tpp"
#endif
