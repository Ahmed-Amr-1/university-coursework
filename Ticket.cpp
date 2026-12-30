#include "Ticket.h"

Ticket::Ticket(int rid, TicketType ticketType, int priority,
               int requestTime, int locationID, int problemCode)
{
    RID = rid;
    type = ticketType;
    PR = priority;
    QT = requestTime;
    LID = locationID;
    PC = problemCode;
    AT = 0;
    ST = 0;
    FT = 0;
    TID = 0;
    status = WAITING;
}

int Ticket::getRID() const
{
    return RID;
}

TicketType Ticket::getType() const
{
    return type;
}

int Ticket::getPR() const
{
    return PR;
}

int Ticket::getQT() const
{
    return QT;
}

int Ticket::getLID() const
{
    return LID;
}

int Ticket::getPC() const
{
    return PC;
}

int Ticket::getAT() const
{
    return AT;
}

int Ticket::getST() const
{
    return ST;
}

int Ticket::getFT() const
{
    return FT;
}

int Ticket::getTID() const
{
    return TID;
}

TicketStatus Ticket::getStatus() const
{
    return status;
}

int Ticket::getWaitingTime() const
{
    if (status != COMPLETED)
        return 0;

    return ST - QT;
}

int Ticket::getResolutionTime() const
{
    if (status != COMPLETED)
        return 0;

    return FT - QT;
}

void Ticket::setAT(int assignmentTime)
{
    AT = assignmentTime;
}

void Ticket::setST(int startTime)
{
    ST = startTime;
}

void Ticket::setFT(int finishTime)
{
    FT = finishTime;
}

void Ticket::setTID(int id)
{
    TID = id;
}

void Ticket::setStatus(TicketStatus newStatus)
{
    status = newStatus;
}

ostream& operator<<(ostream& out, const Ticket& ticket)
{
    out << ticket.RID;
    return out;
}
