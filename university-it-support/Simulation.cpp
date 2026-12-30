// by team contributor
#include "Simulation.h"
#include "Organizer.h"
#include "UI.h"
using namespace std;

Simulation::Simulation(Organizer& source, UI& screen) : organizer(source), ui(screen)
{
    unit = organizer.getITUnit();
    busy = organizer.getBusyTechnicians();
    finalMinute = 0;
}

bool Simulation::eventsEmpty()
{
    return organizer.getAllRequests()->isEmpty() &&
           organizer.getAllCancellations()->isEmpty();
}

int Simulation::getFinalMinute() const
{
    return finalMinute;
}

bool Simulation::run(bool silent)
{
    if (silent)
        ui.showMessage("Silent Mode\nSimulation Starts...");

    for (int minute = 1; ; minute++)
    {
        organizer.finishDue(minute);              // 1. complete
        organizer.receiveRequests(minute);        // 2. arrivals
        organizer.cancelRequests(minute);         // 3. cancellations
        unit->assignWaiting(minute, organizer);   // 4. assign
        finalMinute = minute;

        if (!silent) ui.showState(minute, organizer);   // 5. display

        // Done only when nothing is left to arrive, nobody is working,
        // and nothing is waiting.
        if (eventsEmpty() && busy->isEmpty())
        {
            if (unit->isWaitingEmpty())
            {
                if (!silent)
                    ui.showFinished(minute);
                return true;
            }
            // Tickets are waiting but no technician of the right type exists
            // (for example an SR ticket and no ST). Stop - do not loop forever.
            ui.showMessage("Simulation stopped: no eligible technician for remaining tickets.");
            return false;
        }

        if (!silent && !ui.waitForEnter())
        {
            ui.showMessage("Simulation stopped: input ended.");
            return false;
        }
    }
}
