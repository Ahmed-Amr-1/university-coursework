#include "Organizer.h"
#include "Output.h"
#include <fstream>
#include <iostream>
using namespace std;

Cancellation::Cancellation(int ct, int rid)
{
    CT = ct;
    RID = rid;
}

int Cancellation::getCT() const
{
    return CT;
}

int Cancellation::getRID() const
{
    return RID;
}

Ticket* Organizer::findRequest(int rid)
{
    Ticket* match = nullptr;
    int n = requestIndex.getCount();
    for (int i = 0; i < n; ++i)
    {
        Ticket* ticket = requestIndex.dequeue();
        if (ticket->getRID() == rid) match = ticket;
        requestIndex.enqueue(ticket);
    }
    return match;
}

const Organizer::Problem* Organizer::findProblem(int pc)
{
    if (pc < 1 || pc > problemCount) return nullptr;
    const Problem* match = nullptr;
    int n = problems.getCount();
    for (int i = 1; i <= n; ++i)
    {
        Problem* problem = problems.dequeue();
        if (i == pc) match = problem;
        problems.enqueue(problem);
    }
    return match;
}

Organizer::Organizer()
{
    locations = nullptr;
    locationCount = 0;
    problemCount = 0;
    stCount = gtCount = 0;
    nrCount = srCount = urCount = 0;
    loaded = false;
}

Organizer::~Organizer()
{
    while (!allRequests.isEmpty()) delete allRequests.dequeue();
    while (!allCancellations.isEmpty()) delete allCancellations.dequeue();
    while (!completed.isEmpty()) delete completed.dequeue();
    while (!cancelled.isEmpty()) delete cancelled.dequeue();
    while (!busy.isEmpty())
    {
        Technician* tech = busy.dequeue();
        delete tech->getCurrentTicket();
        delete tech;
    }
    delete[] locations;
    while (!problems.isEmpty()) delete problems.dequeue();
}

bool Organizer::loadFile(const char* filename)
{
    if (loaded || !filename) return false;
    ifstream file(filename);
    if (!file)
    {
        cout << "Cannot open input file.\n";
        return false;
    }

    loaded = true;
    if (!(file >> locationCount) || locationCount < 0) return false;
    locations = new Location[locationCount];
    for (int i = 0; i < locationCount; i++)
        if (!(file >> locations[i].name)) return false;

    if (!(file >> problemCount) || problemCount < 0) return false;

    for (int i = 0; i < problemCount; i++)
    {
        char category;
        int duration;
        if (!(file >> category >> duration)) return false;
        if ((category != 'B' && category != 'H') || duration <= 0)
            return false;
        Problem* problem = new Problem;
        problem->category = category;
        problem->duration = duration;
        problems.enqueue(problem);
    }

    if (!(file >> stCount >> gtCount) || stCount < 0 || gtCount < 0) return false;
    for (int id = 1; id <= stCount + gtCount; id++)
    {
        TechnicianType type = GT;
        if (id <= stCount) type = ST;
        Technician* tech = new Technician(id, type);
        technicians.enqueue(tech);
        unit.addFreeTechnician(tech);
    }

    int r;
    if (!(file >> r) || r < 0) return false;
    int lastQT = 0;
    for (int i = 0; i < r; i++)
    {
        std::string name;
        int qt, rid, lid, pc, pr = 0;
        if (!(file >> name >> qt >> rid >> lid >> pc)) return false;
        TicketType type;
        if (name == "NR") type = NR;
        else if (name == "SR") type = SR;
        else if (name == "UR")
        {
            type = UR;
            if (!(file >> pr) || pr <= 0) return false;
        }
        else return false;

        if (qt <= 0 || qt < lastQT || rid <= 0 || lid < 1 || lid > locationCount)
            return false;
        const Problem* problem = findProblem(pc);
        if (!problem || problem->category != (type == SR ? 'H' : 'B')) return false;
        if (findRequest(rid)) return false;
        lastQT = qt;

        Ticket* ticket = new Ticket(rid, type, pr, qt, lid, pc);
        allRequests.enqueue(ticket);
        requestIndex.enqueue(ticket);
        locations[lid - 1].requests++;
        if (type == NR) nrCount++;
        else if (type == SR) srCount++;
        else urCount++;
    }

    int c;
    if (!(file >> c) || c < 0) return false;
    int lastCT = 0;
    for (int i = 0; i < c; i++)
    {
        int ct, rid;
        if (!(file >> ct >> rid) || ct <= 0 || ct < lastCT || rid <= 0)
            return false;
        allCancellations.enqueue(new Cancellation(ct, rid));
        lastCT = ct;
    }
    file >> ws;
    return file.eof();
}

void Organizer::releaseAllRequestsToWaiting()
{
    while (!allRequests.isEmpty())
        unit.addTicket(allRequests.dequeue());
}

void Organizer::finishDue(int minute)
{
    while (!busy.isEmpty() &&
           busy.peek()->getCurrentTicket()->getFT() == minute)
    {
        Technician* tech = busy.dequeue();
        Ticket* ticket = tech->completeTicket(minute);
        if (ticket == nullptr)
        {
            busy.enqueue(tech);
            return;
        }
        completed.enqueue(ticket);
        if (ticket->getType() == NR) ++completedNR;
        else if (ticket->getType() == SR) ++completedSR;
        else ++completedUR;
        unit.addFreeTechnician(tech);
    }
}

void Organizer::receiveRequests(int minute)
{
    while (!allRequests.isEmpty() && allRequests.peek()->getQT() <= minute)
        unit.addTicket(allRequests.dequeue());
}

void Organizer::cancelRequests(int minute)
{
    while (!allCancellations.isEmpty() &&
           allCancellations.peek()->getCT() <= minute)
    {
        Cancellation* event = allCancellations.dequeue();
        int rid = event->getRID();

        delete event;
        Ticket* ticket = findRequest(rid);
        if (!ticket || ticket->getType() != NR || ticket->getQT() > minute)
            continue;

        if (ticket->getStatus() == WAITING)
        {
            if (!unit.cancelNRByID(rid)) continue;
            ticket->setStatus(CANCELLED);
        }
        else if (ticket->getStatus() == IN_SERVICE)
        {
            Technician* tech = busy.removeByTicketID(rid, true);
            if (tech == nullptr)
                continue;
            ticket = tech->releaseTicket(minute);
            if (ticket == nullptr)
            {
                busy.enqueue(tech);
                continue;
            }
            unit.addFreeTechnician(tech);
        }
        else continue;
        cancelled.enqueue(ticket);
    }
}

int Organizer::getCompletedCount(TicketType type) const
{
    if (type == NR) return completedNR;
    if (type == SR) return completedSR;
    return type == UR ? completedUR : 0;
}

int Organizer::getAcceptedCancellationCount() const
{
    return cancelled.getCount();
}

int Organizer::getLocationRequestCount(int lid) const
{
    if (lid < 1 || lid > locationCount) return 0;
    return locations[lid - 1].requests;
}

ITUnit* Organizer::getITUnit()
{
    return &unit;
}

Queue<Ticket*>* Organizer::getAllRequests()
{
    return &allRequests;
}

Queue<Cancellation*>* Organizer::getAllCancellations()
{
    return &allCancellations;
}

BusyTech_PQ* Organizer::getBusyTechnicians()
{
    return &busy;
}

Queue<Ticket*>* Organizer::getCompleted()
{
    return &completed;
}

Queue<Ticket*>* Organizer::getCancelled()
{
    return &cancelled;
}

int Organizer::getLocationCount() const
{
    return locationCount;
}

int Organizer::getRequestCount() const
{
    return nrCount + srCount + urCount;
}

int Organizer::getNRCount() const
{
    return nrCount;
}

int Organizer::getSRCount() const
{
    return srCount;
}

int Organizer::getURCount() const
{
    return urCount;
}

int Organizer::getCancellationCount()
{
    return allCancellations.getCount();
}

int Organizer::getSTCount() const
{
    return stCount;
}

int Organizer::getGTCount() const
{
    return gtCount;
}

int Organizer::getProblemDuration(int pc)
{
    const Problem* problem = findProblem(pc);
    return problem ? problem->duration : 0;
}

Queue<Technician*>* Organizer::getTechnicians()
{
    return &technicians;
}

bool Organizer::writeOutput(const string& filename, int minute)
{
    if (completed.getCount() + cancelled.getCount() != getRequestCount())
        return false;
    return ::writeOutput(filename.c_str(), *this, minute);
}
