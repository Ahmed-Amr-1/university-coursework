#include "NR_Queue.h"

Ticket* NR_Queue::cancelByID(int rid)
{
    TicketNode* previous = nullptr;
    TicketNode* node = front;

    while (node != nullptr)
    {
        Ticket* ticket = node->data;

        if (ticket->getRID() == rid && ticket->getType() == NR)
        {
            if (previous == nullptr)
                front = node->next;
            else
                previous->next = node->next;

            if (node == rear)
                rear = previous;

            delete node;
            count--;
            return ticket;
        }
        previous = node;
        node = node->next;
    }
    return nullptr;
}
