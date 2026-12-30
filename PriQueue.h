// by ahmed
#ifndef PRI_QUEUE_H
#define PRI_QUEUE_H
#include <iostream>
#include "Ticket.h"
#include "Technician.h"
using namespace std;

template <class T>
class PriQueue
{

protected:
    struct Node
    {
        T data;
        Node* next;
    };
    Node* front;
    int count;
    bool byFinishTime;

    bool comesFirst(Ticket* a, Ticket* b)
    {
        if (a->getPR() != b->getPR()) return a->getPR() > b->getPR();
        if (a->getQT() != b->getQT()) return a->getQT() < b->getQT();
        return a->getRID() < b->getRID();
    }

    bool comesFirst(Technician* a, Technician* b)
    {
        if (!byFinishTime)
            return a->getID() < b->getID();

        Ticket* ta = a->getCurrentTicket();
        Ticket* tb = b->getCurrentTicket();

        if (ta == nullptr && tb == nullptr)
            return a->getID() < b->getID();
        if (ta == nullptr) return false;
        if (tb == nullptr) return true;

        if (ta->getFT() != tb->getFT())
        return ta->getFT() < tb->getFT();

        return ta->getRID() < tb->getRID();
    }

public:
    PriQueue()
    {
        front = nullptr;
        count = 0;
        byFinishTime = false;
    }

    ~PriQueue()
    {
        while (!isEmpty()) dequeue();
    }

    bool isEmpty() const
    {
        return front == nullptr;
    }

    int getCount() const
    {
        return count;
    }

    void enqueue(T item)
    {
        if (item == nullptr) return;
        Node* n = new Node;
        n->data = item;
        n->next = nullptr;

        if (front == nullptr || comesFirst(item, front->data))
        {
            n->next = front;
            front = n;
        }

        else
        {
            Node* p = front;
            while (p->next != nullptr && !comesFirst(item, p->next->data))
                p = p->next;
            n->next = p->next;
            p->next = n;
        }
        count++;
    }

    T peek() const
    {
        if (isEmpty()) return nullptr;
        return front->data;
    }

    T dequeue()
    {
        if (isEmpty()) return nullptr;
        Node* n = front;
        T item = n->data;
        front = front->next;
        delete n;
        count--;
        return item;
    }

    void print() const
    {
        Node* p = front;
        while (p != nullptr)
        {
            cout << *(p->data);
            if (p->next != nullptr) cout << " ";
            p = p->next;
        }
    }
};
#endif
