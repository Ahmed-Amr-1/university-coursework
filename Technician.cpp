#include "Technician.h"

Technician::Technician(int id, TechnicianType technicianType)
{
    ID = id;
    type = technicianType;
    currentTicket = nullptr;
    busyTime = 0;
}

int Technician::getID() const
{
    return ID;
}

TechnicianType Technician::getType() const
{
    return type;
}

Ticket* Technician::getCurrentTicket() const
{
    return currentTicket;
}

int Technician::getBusyTime() const
{
    return busyTime;
}

bool Technician::isBusy() const
{
    return currentTicket != nullptr;
}

bool Technician::assignTicket(Ticket* ticket)
{
    if (ticket == nullptr || isBusy())
        return false;
    if (ticket->getStatus() != WAITING)
        return false;
    if (ticket->getType() == NR && type != GT)
        return false;
    if (ticket->getType() == SR && type != ST)
        return false;

    currentTicket = ticket;
    ticket->setTID(ID);
    ticket->setStatus(IN_SERVICE);
    return true;
}

Ticket* Technician::completeTicket(int minute)
{
    if (!isBusy() || minute != currentTicket->getFT())
        return nullptr;
    if (currentTicket->getAT() <= 0 || minute <= currentTicket->getAT())
        return nullptr;

    Ticket* finished = currentTicket;
    busyTime += minute - finished->getAT();
    finished->setStatus(COMPLETED);
    currentTicket = nullptr;
    return finished;
}

Ticket* Technician::releaseTicket(int minute)
{
    if (!isBusy() || currentTicket->getType() != NR)
        return nullptr;
    if (currentTicket->getAT() <= 0 || minute <= currentTicket->getAT())
        return nullptr;
    if (minute >= currentTicket->getFT())
        return nullptr;

    Ticket* released = currentTicket;
    busyTime += minute - released->getAT();
    released->setStatus(CANCELLED);
    currentTicket = nullptr;
    return released;
}

ostream& operator<<(ostream& out, const Technician& technician)
{
    out << technician.ID;
    return out;
}
