// by team contributor
#ifndef SIMULATION_H
#define SIMULATION_H
#include "ITUnit.h"
#include "BusyTech_PQ.h"
using namespace std;

class Organizer;
class UI;

// Runs the minute loop. It only coordinates: Organizer handles the events
// (finish / arrivals / cancellations), ITUnit does the assignment, UI shows.
class Simulation
{
private:
    Organizer& organizer;
    UI& ui;
    ITUnit* unit;
    BusyTech_PQ* busy;
    int finalMinute;

    bool eventsEmpty();

public:
    Simulation(Organizer& source, UI& screen);

    // true  = every request is finished or cancelled.
    // false = stopped early (remaining tickets can never be served, or the
    //         input ended in Interactive mode).
    bool run(bool silent);

    int getFinalMinute() const;
};
#endif
