// -Ahmed Amr

#include "LinkedQueue.h"

LinkedQueue::LinkedQueue()
{
    front = nullptr;
    rear = nullptr;
    count = 0;
}

LinkedQueue::~LinkedQueue()
{
    while (!isEmpty()) dequeue();
}

bool LinkedQueue::isEmpty() const
{
    return front == nullptr;
}

int LinkedQueue::getCount() const
{
    return count;
}

void LinkedQueue::enqueue(Ticket* ticket)
{
    if (ticket == nullptr) return;
    TicketNode* n = new TicketNode;
    n->data = ticket;
    n->next = nullptr;
    if (isEmpty()) front = n;
    else rear->next = n;
    rear = n;
    count++;
}

Ticket* LinkedQueue::peek() const
{
    if (isEmpty()) return nullptr;
    return front->data;
}

Ticket* LinkedQueue::dequeue()
{
    if (isEmpty()) return nullptr;
    TicketNode* n = front;
    Ticket* result = n->data;
    front = front->next;
    if (front == nullptr) rear = nullptr;
    delete n;
    count--;
    return result;
}

void LinkedQueue::print() const
{
    TicketNode* p = front;
    while (p != nullptr)
    {

        cout << p->data->getRID();
        if (p->next != nullptr) cout << " ";
        p = p->next;
    }
}
