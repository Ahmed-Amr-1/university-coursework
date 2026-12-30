#ifndef TICKET_H
#define TICKET_H
#include <iostream>
using namespace std;

enum TicketType
{
    NR, SR, UR
};

enum TicketStatus
{
    WAITING, IN_SERVICE, COMPLETED, CANCELLED
};

class Ticket
{
private:
    int RID;
    TicketType type;
    int PR, QT, LID, PC;
    int AT, ST, FT;
    int TID;
    TicketStatus status;

public:
    Ticket(int rid, TicketType ticketType, int priority,
           int requestTime, int locationID, int problemCode);

    int getRID() const;
    TicketType getType() const;
    int getPR() const;
    int getQT() const;
    int getLID() const;
    int getPC() const;
    int getAT() const;
    int getST() const;
    int getFT() const;
    int getTID() const;
    TicketStatus getStatus() const;

    int getWaitingTime() const;
    int getResolutionTime() const;

    void setAT(int assignmentTime);
    void setST(int startTime);
    void setFT(int finishTime);
    void setTID(int id);
    void setStatus(TicketStatus newStatus);

    friend ostream& operator<<(ostream& out, const Ticket& ticket);
};

#endif
