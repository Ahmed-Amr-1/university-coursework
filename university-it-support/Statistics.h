#ifndef STATISTICS_H
#define STATISTICS_H
#include <ostream>
class Organizer;

class Statistics
{
public:
    static void writeStatistics(std::ostream& file, Organizer& organizer, int minute);
};
#endif
