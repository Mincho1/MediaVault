#include "CDRom.h"
#include <cmath>
#include <stdexcept>
#include <string>
using namespace std;

CDRom::CDRom() : MediaItem(), capacity(1.0)
{
}
CDRom::CDRom(int i, string t, string a, int y, double n, bool v)
    : MediaItem(i, move(t), move(a), y, v), capacity(n)
{
    if (!isfinite(n) || n <= 0)
        throw invalid_argument("CD-ROM capacity must be finite and positive");
}
double CDRom::getCapacity() const
{
    return capacity;
}
void CDRom::setCapacity(double v)
{
    if (!isfinite(v) || v <= 0)
        throw invalid_argument("CD-ROM capacity must be finite and positive");
    capacity = v;
}
string CDRom::getType() const
{
    return "CDRom";
}
string CDRom::getSpecificData() const
{
    return "capacityGB=" + to_string(capacity);
}
