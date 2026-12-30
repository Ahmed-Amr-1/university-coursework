// by ahmed
#ifndef NR_QUEUE_H
#define NR_QUEUE_H
#include "LinkedQueue.h"
using namespace std;

class NR_Queue : public LinkedQueue
{

public:
    Ticket* cancelByID(int rid);
};
#endif
