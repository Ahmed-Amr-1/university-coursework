// by team contributor
#include "UI.h"
#include <iostream>
#include <limits>
#include "Organizer.h"
using namespace std;

bool UI::readFileNames(string& inputName, string& outputName)
{
    cout << "Team 21 - IT Support\n";

    cout << "Enter input filename: ";
    cin >> ws;
    if (!getline(cin, inputName) || inputName.empty()) return false;

    cout << "Enter output filename: ";
    cin >> ws;
    if (!getline(cin, outputName) || outputName.empty()) return false;

    return true;
}

int UI::readMode()
{
    cout << "\nRun mode:\n"
         << "1. Interactive (show every minute, press Enter to continue)\n"
         << "2. Silent (no pause)\n"
         << "Enter choice: ";

    int mode;
    if (!(cin >> mode) || (mode != 1 && mode != 2)) return 0;

    // Throw away the rest of the line, so the next Enter press is read cleanly.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return mode;
}

bool UI::waitForEnter()
{
    cout << "Press Enter for next minute..." << flush;
    string line;
    return static_cast<bool>(getline(cin, line));
}

void UI::showLoaded(Organizer& organizer)
{
    cout << "\nRequests loaded: " << organizer.getRequestCount()
         << " [NR:" << organizer.getNRCount()
         << " SR:" << organizer.getSRCount()
         << " UR:" << organizer.getURCount() << "]\n";
    cout << "Cancellation records: " << organizer.getCancellationCount() << "\n";
}

void UI::showWaiting(ITUnit* unit)
{
    cout << "Waiting UR [" << unit->getWaitingCount(UR) << "]: ";
    unit->printWaiting(UR);

    cout << "\nWaiting SR [" << unit->getWaitingCount(SR) << "]: ";
    unit->printWaiting(SR);

    cout << "\nWaiting NR [" << unit->getWaitingCount(NR) << "]: ";
    unit->printWaiting(NR);

    cout << "\nFree ST: " << unit->getFreeCount(ST)
         << " | Free GT: " << unit->getFreeCount(GT) << "\n";
}

// Prints the busy technicians without any array. The list is ordered by
// (finish time, RID), which is a strict order, so taking every technician out
// and putting them back in the same order leaves the list exactly as it was.
void UI::showWorking(BusyTech_PQ* busy)
{
    Queue<Technician*> held;

    while (!busy->isEmpty())
    {
        Technician* tech = busy->dequeue();
        cout << (tech->getType() == ST ? "ST" : "GT") << tech->getID()
             << " -> RID " << tech->getCurrentTicket()->getRID() << "  ";
        held.enqueue(tech);
    }

    while (!held.isEmpty()) busy->enqueue(held.dequeue());
}

void UI::showState(int minute, Organizer& organizer)
{
    cout << "\nMinute " << minute << ":\n";

    showWaiting(organizer.getITUnit());

    BusyTech_PQ* busy = organizer.getBusyTechnicians();
    cout << "Working [" << busy->getCount() << "]: ";
    showWorking(busy);

    cout << "\nCompleted [" << organizer.getCompleted()->getCount() << "]: ";
    organizer.getCompleted()->print();

    cout << "\nCancelled [" << organizer.getCancelled()->getCount() << "]: ";
    organizer.getCancelled()->print();

    cout << "\n";
}

void UI::showMessage(const string& text)
{
    cout << "\n" << text << "\n";
}

void UI::showFinished(int minute)
{
    cout << "\nFinished at minute " << minute << ".\n";
}
