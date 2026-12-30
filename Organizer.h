#ifndef ORGANIZER_H
#define ORGANIZER_H
#include <string>
#include "Queue.h"
#include "ITUnit.h"
#include "BusyTech_PQ.h"

class Cancellation
{
private:
    int CT, RID;
public:
    Cancellation(int ct, int rid);
    int getCT() const;
    int getRID() const;
};

class Organizer
{
private:
    Queue<Ticket*> allRequests;
    Queue<Cancellation*> allCancellations;
    Queue<Ticket*> completed;
    Queue<Ticket*> cancelled;
    BusyTech_PQ busy;
    ITUnit unit;

    struct Location
    {
        std::string name;
        int requests = 0;
    };
    struct Problem
    {
        char category;
        int duration;
    };

    Location* locations;
    Queue<Problem*> problems;
    Queue<Ticket*> requestIndex;
    int completedNR = 0, completedSR = 0, completedUR = 0;

    Ticket* findRequest(int rid);
    const Problem* findProblem(int pc);

    int locationCount, problemCount;
    int stCount, gtCount;
    int nrCount, srCount, urCount;
    bool loaded;
    Queue<Technician*> technicians;
    Organizer(const Organizer&);
    Organizer& operator=(const Organizer&);
public:
    Queue<Technician*>* getTechnicians();
    bool writeOutput(const std::string& filename, int minute);
    Organizer();
    ~Organizer();

    bool loadFile(const char* filename);

    void releaseAllRequestsToWaiting();

    void finishDue(int minute);
    void receiveRequests(int minute);
    void cancelRequests(int minute);

    int getCompletedCount(TicketType type) const;
    int getAcceptedCancellationCount() const;
    int getLocationRequestCount(int lid) const;

    ITUnit* getITUnit();
    Queue<Ticket*>* getAllRequests();
    Queue<Cancellation*>* getAllCancellations();
    BusyTech_PQ* getBusyTechnicians();
    Queue<Ticket*>* getCompleted();
    Queue<Ticket*>* getCancelled();
    int getLocationCount() const;
    int getRequestCount() const;
    int getNRCount() const;
    int getSRCount() const;
    int getURCount() const;
    int getCancellationCount();
    int getSTCount() const;
    int getGTCount() const;
    int getProblemDuration(int pc);
};
#endif
