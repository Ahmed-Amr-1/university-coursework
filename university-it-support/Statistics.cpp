#include "Statistics.h"
#include "Organizer.h"
#include <iomanip>
using namespace std;

void Statistics::writeStatistics(ostream& file, Organizer& organizer, int minute)
{
    Queue<Ticket*>* completed = organizer.getCompleted();
    int count = completed->getCount();
    long long waiting = 0, resolution = 0;
    for (int i = 0; i < count; i++)
    {
        Ticket* ticket = completed->dequeue();
        waiting += ticket->getST() - ticket->getQT();
        resolution += ticket->getFT() - ticket->getQT();
        completed->enqueue(ticket);
    }

    double avgWaiting = 0, avgResolution = 0;
    if (count > 0)
    {
        avgWaiting = 1.0 * waiting / count;
        avgResolution = 1.0 * resolution / count;
    }

    file << "\nRequests: " << organizer.getRequestCount()
         << " (NR: " << organizer.getNRCount() << ", SR: " << organizer.getSRCount()
         << ", UR: " << organizer.getURCount() << ")\n";
    file << "Completed: " << count
         << " (NR: " << organizer.getCompletedCount(NR)
         << ", SR: " << organizer.getCompletedCount(SR)
         << ", UR: " << organizer.getCompletedCount(UR) << ")\n";
    file << "Cancelled: " << organizer.getAcceptedCancellationCount() << "\n";
    file << "Locations: " << organizer.getLocationCount() << "\n";
    for (int i = 1; i <= organizer.getLocationCount(); i++)
        file << "Location " << i << ": " << organizer.getLocationRequestCount(i) << "\n";

    Queue<Technician*>* technicians = organizer.getTechnicians();
    int techCount = technicians->getCount();
    file << "Technicians: " << techCount << " (ST: " << organizer.getSTCount()
         << ", GT: " << organizer.getGTCount() << ")\n";
    long long totalBusy = 0;
    for (int i = 0; i < techCount; i++)
    {
        Technician* tech = technicians->dequeue();
        totalBusy += tech->getBusyTime();
        file << "Busy Time ID " << tech->getID() << ": " << tech->getBusyTime() << "\n";
        technicians->enqueue(tech);
    }

    double avgBusy = 0, utilization = 0;
    if (techCount > 0) avgBusy = 1.0 * totalBusy / techCount;
    if (techCount > 0 && minute > 0)
        utilization = 100.0 * totalBusy / (1.0 * techCount * minute);

    file << "Total Busy Time: " << totalBusy << "\n";
    file << "Simulation Time: " << minute << "\n";
    file << fixed << setprecision(2);
    file << "Average Waiting Time: " << avgWaiting << "\n";
    file << "Average Resolution Time: " << avgResolution << "\n";
    file << "Average Busy Time: " << avgBusy << "\n";
    file << "Utilization: " << utilization << "%\n";
}
