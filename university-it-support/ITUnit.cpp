// by team contributor
#include "ITUnit.h"
#include "Organizer.h"
using namespace std;

void ITUnit::addTicket(Ticket* ticket)
{
    if (ticket == nullptr) return;
    if (ticket->getType() == UR) waitingUR.enqueue(ticket);
    else if (ticket->getType() == SR) waitingSR.enqueue(ticket);
    else waitingNR.enqueue(ticket);
}

Ticket* ITUnit::removeTicket(TicketType type)
{
    if (type == UR) return waitingUR.dequeue();
    if (type == SR) return waitingSR.dequeue();
    return waitingNR.dequeue();
}

Ticket* ITUnit::peekTicket(TicketType type) const
{
    if (type == UR) return waitingUR.peek();
    if (type == SR) return waitingSR.peek();
    return waitingNR.peek();
}

Ticket* ITUnit::cancelNRByID(int rid)
{
    return waitingNR.cancelByID(rid);
}

void ITUnit::addFreeTechnician(Technician* tech)
{
    if (tech == nullptr) return;
    if (tech->getType() == ST) freeST.enqueue(tech);
    else freeGT.enqueue(tech);
}

Technician* ITUnit::removeFreeTechnician(TechnicianType type)
{
    if (type == ST) return freeST.dequeue();
    return freeGT.dequeue();
}

int ITUnit::getWaitingCount(TicketType type) const
{
    if (type == UR) return waitingUR.getCount();
    if (type == SR) return waitingSR.getCount();
    return waitingNR.getCount();
}

int ITUnit::getFreeCount(TechnicianType type) const
{
    if (type == ST) return freeST.getCount();
    return freeGT.getCount();
}

bool ITUnit::isWaitingEmpty() const
{
    return waitingUR.isEmpty() && waitingSR.isEmpty() && waitingNR.isEmpty();
}

void ITUnit::printWaiting(TicketType type) const
{
    if (type == UR) waitingUR.print();
    else if (type == SR) waitingSR.print();
    else waitingNR.print();
}

void ITUnit::assignType(int minute, TicketType requestType,
                        TechnicianType techType, Organizer& organizer)
{
    BusyTech_PQ* busy = organizer.getBusyTechnicians();

    while (getWaitingCount(requestType) > 0 && getFreeCount(techType) > 0)
    {
        Ticket* ticket = removeTicket(requestType);
        Technician* tech = removeFreeTechnician(techType);

        if (!tech->assignTicket(ticket))
        {
            // The pairs used in assignWaiting() are always valid, so this
            // should never happen. If it does, undo and stop: never loop forever.
            addTicket(ticket);
            addFreeTechnician(tech);
            return;
        }

        ticket->setAT(minute);
        ticket->setST(minute);
        ticket->setFT(minute + organizer.getProblemDuration(ticket->getPC()));

        busy->enqueue(tech);   // after FT is set, because the busy list is ordered by FT
    }
}

void ITUnit::assignWaiting(int minute, Organizer& organizer)
{
    assignType(minute, UR, GT, organizer);
    assignType(minute, UR, ST, organizer);
    assignType(minute, SR, ST, organizer);
    assignType(minute, NR, GT, organizer);
}

ITUnit::~ITUnit()
{
    while (!waitingUR.isEmpty()) delete waitingUR.dequeue();
    while (!waitingSR.isEmpty()) delete waitingSR.dequeue();
    while (!waitingNR.isEmpty()) delete waitingNR.dequeue();
    while (!freeST.isEmpty()) delete freeST.dequeue();
    while (!freeGT.isEmpty()) delete freeGT.dequeue();
}
