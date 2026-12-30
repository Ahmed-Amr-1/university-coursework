#include "Output.h"
#include "Organizer.h"
#include "Statistics.h"
#include <fstream>
using namespace std;

bool writeOutput(const char* fileName, Organizer& organizer, int finalMinute)
{
    if (fileName == nullptr || finalMinute < 1)
        return false;

    ofstream out(fileName);
    if (!out)
        return false;

    out << "FT RID QT WT ST AT TID LID\n";
    Queue<Ticket*>* completed = organizer.getCompleted();
    int count = completed->getCount();

    // One full round keeps the FT and RID order for Statistics.
    for (int i = 0; i < count; i++)
    {
        Ticket* ticket = completed->dequeue();
        if (ticket != nullptr && ticket->getStatus() == COMPLETED)
        {
            out << ticket->getFT() << " " << ticket->getRID() << " "
                << ticket->getQT() << " " << ticket->getWaitingTime() << " "
                << ticket->getST() << " " << ticket->getAT() << " "
                << ticket->getTID() << " " << ticket->getLID() << "\n";
        }
        completed->enqueue(ticket);
    }

    Statistics::writeStatistics(out, organizer, finalMinute);
    out.close();
    return !out.fail();
}
