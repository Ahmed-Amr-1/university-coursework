// by team contributor
#ifndef UI_H
#define UI_H
#include <string>
using namespace std;

class Organizer;
class ITUnit;
class BusyTech_PQ;

// Console only. UI never opens project files: Organizer reads / writes them.
class UI
{
private:
    void showWorking(BusyTech_PQ* busy);

public:
    // ----- input -----
    bool readFileNames(string& inputName, string& outputName);
    int readMode();            // 1 = Interactive, 2 = Silent, 0 = invalid
    bool waitForEnter();       // false if the input stream ended

    // ----- output -----
    void showLoaded(Organizer& organizer);
    void showWaiting(ITUnit* unit);
    void showState(int minute, Organizer& organizer);
    void showMessage(const string& text);
    void showFinished(int minute);
};
#endif
