#include "VideoCassette.h"
#include <stdexcept>
using namespace std;

VideoCassette::VideoCassette() : MediaItem(), duration(1)
{
}
VideoCassette::VideoCassette(int i, string t, string a, int y, int n, bool v)
    : MediaItem(i, move(t), move(a), y, v), duration(n)
{
    if (n <= 0)
        throw invalid_argument("Duration must be positive");
}
int VideoCassette::getDuration() const
{
    return duration;
}
void VideoCassette::setDuration(int v)
{
    if (v <= 0)
        throw invalid_argument("Duration must be positive");
    duration = v;
}
string VideoCassette::getType() const
{
    return "VideoCassette";
}
string VideoCassette::getSpecificData() const
{
    return "videoMinutes=" + to_string(duration);
}
