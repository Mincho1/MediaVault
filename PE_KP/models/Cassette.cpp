#include "Cassette.h"
#include <stdexcept>
using namespace std;

Cassette::Cassette() : MediaItem(), duration(1)
{
}
Cassette::Cassette(int i, string t, string a, int y, int n, bool v)
    : MediaItem(i, move(t), move(a), y, v), duration(n)
{
    if (n <= 0)
        throw invalid_argument("Duration must be positive");
}
int Cassette::getDuration() const
{
    return duration;
}
void Cassette::setDuration(int v)
{
    if (v <= 0)
        throw invalid_argument("Duration must be positive");
    duration = v;
}
string Cassette::getType() const
{
    return "Cassette";
}
string Cassette::getSpecificData() const
{
    return "audioMinutes=" + to_string(duration);
}
