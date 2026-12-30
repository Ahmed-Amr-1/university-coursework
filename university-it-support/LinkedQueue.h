// by ahmed
#ifndef LINKEDQUEUE_H
#define LINKEDQUEUE_H
#include <iostream>
#include "Ticket.h"
using namespace std;

struct TicketNode
{
    Ticket* data;
    TicketNode* next;
};

class LinkedQueue
{
protected:
    TicketNode* front;
    TicketNode* rear;
    int count;

public:
    LinkedQueue();

    ~LinkedQueue();

    bool isEmpty() const;

    int getCount() const;

    void enqueue(Ticket* ticket);

    Ticket* peek() const;

    Ticket* dequeue();

    void print() const;
};
#endif
