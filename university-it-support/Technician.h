#ifndef TECHNICIAN_H
#define TECHNICIAN_H
#include "Ticket.h"
using namespace std;

enum TechnicianType
{
    ST, GT
};

class Technician
{
private:
    int ID;
    TechnicianType type;
    Ticket* currentTicket;
    int busyTime;

public:
    Technician(int id, TechnicianType technicianType);

    int getID() const;
    TechnicianType getType() const;
    Ticket* getCurrentTicket() const;
    int getBusyTime() const;
    bool isBusy() const;

    bool assignTicket(Ticket* ticket);
    Ticket* completeTicket(int minute);
    Ticket* releaseTicket(int minute);

    friend ostream& operator<<(ostream& out, const Technician& technician);
};

#endif
