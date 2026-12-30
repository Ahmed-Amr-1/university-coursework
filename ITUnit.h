// by team contributor
#ifndef ITUNIT_H
#define ITUNIT_H
#include "LinkedQueue.h"
#include "NR_Queue.h"
#include "PriQueue.h"
using namespace std;

// Organizer.h includes this file, so here we only announce that Organizer exists.
class Organizer;

class ITUnit
{
private:
    PriQueue<Ticket*> waitingUR;
    LinkedQueue waitingSR;
    NR_Queue waitingNR;
    PriQueue<Technician*> freeST;
    PriQueue<Technician*> freeGT;

    // Gives waiting tickets of one type to free technicians of one type.
    void assignType(int minute, TicketType requestType,
                    TechnicianType techType, Organizer& organizer);

public:
    void addTicket(Ticket* ticket);
    Ticket* removeTicket(TicketType type);
    Ticket* peekTicket(TicketType type) const;
    Ticket* cancelNRByID(int rid);

    void addFreeTechnician(Technician* tech);
    Technician* removeFreeTechnician(TechnicianType type);

    int getWaitingCount(TicketType type) const;
    int getFreeCount(TechnicianType type) const;
    bool isWaitingEmpty() const;
    void printWaiting(TicketType type) const;

    // One call does the whole assignment step of a minute:
    // UR -> GT, UR -> ST, SR -> ST, NR -> GT (in this order).
    void assignWaiting(int minute, Organizer& organizer);

    ~ITUnit();
};
#endif
