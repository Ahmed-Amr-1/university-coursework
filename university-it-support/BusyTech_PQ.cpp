// -Ahmed Amr

#include "BusyTech_PQ.h"

BusyTech_PQ::BusyTech_PQ()
{
    byFinishTime = true;
}

Technician* BusyTech_PQ::removeByTicketID(int rid, bool normalOnly)
{
    Node* p = front;
    Node* previous = nullptr;
    while (p != nullptr)
    {
        Ticket* ticket = p->data->getCurrentTicket();
        if (ticket != nullptr && ticket->getRID() == rid &&
            (!normalOnly || ticket->getType() == NR))
        {
            if (previous == nullptr) front = p->next;
            else previous->next = p->next;
            Technician* result = p->data;
            delete p;
            count--;
            return result;
        }
        previous = p;
        p = p->next;
    }
    return nullptr;
}

Technician* BusyTech_PQ::findByTechnicianID(int id) const
{
    const Node* node = front;
    while (node != nullptr)
    {

        if (node->data->getID() == id)
            return node->data;
        node = node->next;
    }
    return nullptr;
}
