// by ahmed
#ifndef BUSYTECH_PQ_H
#define BUSYTECH_PQ_H
#include "PriQueue.h"
using namespace std;

class BusyTech_PQ : public PriQueue<Technician*>
{
public:
    BusyTech_PQ();

    Technician* removeByTicketID(int rid, bool normalOnly = false);
    Technician* findByTechnicianID(int id) const;
};
#endif
