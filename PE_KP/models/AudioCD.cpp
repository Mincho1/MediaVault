#include "AudioCD.h"
#include <stdexcept>
using namespace std;

AudioCD::AudioCD() : MediaItem(), tracks(1)
{
}
AudioCD::AudioCD(int i, string t, string a, int y, int n, bool v)
    : MediaItem(i, move(t), move(a), y, v), tracks(n)
{
    if (n <= 0)
        throw invalid_argument("Track count must be positive");
}
int AudioCD::getTracks() const
{
    return tracks;
}
void AudioCD::setTracks(int v)
{
    if (v <= 0)
        throw invalid_argument("Track count must be positive");
    tracks = v;
}
string AudioCD::getType() const
{
    return "AudioCD";
}
string AudioCD::getSpecificData() const
{
    return "tracks=" + to_string(tracks);
}
