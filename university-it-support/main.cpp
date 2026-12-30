// by team contributor
#include <iostream>
#include <cctype>
#include <string>
#include "Organizer.h"
#include "UI.h"
#include "Simulation.h"
using namespace std;

// Same text ignoring upper / lower case (Windows file names are not case sensitive).
static bool sameName(const string& a, const string& b)
{
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++)
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return false;
    return true;
}

int main()
{
    UI ui;

    string inputName, outputName;
    if (!ui.readFileNames(inputName, outputName))
    {
        cout << "Invalid file name.\n";
        return 1;
    }

    // Writing the output over the input file would destroy the input.
    if (sameName(inputName, outputName))
    {
        cout << "The output file name must be different from the input file name.\n";
        return 1;
    }

    int mode = ui.readMode();
    if (mode == 0)
    {
        cout << "Invalid mode.\n";
        return 1;
    }

    Organizer organizer;
    if (!organizer.loadFile(inputName.c_str()))
    {
        cout << "Input error: check filename or file format.\n";
        return 1;
    }

    if (mode == 1) ui.showLoaded(organizer);

    Simulation simulation(organizer, ui);
    if (!simulation.run(mode == 2))
    {
        ui.showMessage("The simulation did not finish normally, so no output file is written.");
        return 1;
    }

    if (!organizer.writeOutput(outputName, simulation.getFinalMinute()))
    {
        ui.showMessage("Error: the output file could not be written.");
        return 1;
    }

    ui.showMessage("Simulation ends, Output file created.");
    return 0;
}
