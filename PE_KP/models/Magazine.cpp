#include "Magazine.h"
#include <stdexcept>
using namespace std;

Magazine::Magazine() : MediaItem(), issueNumber(1)
{
}
Magazine::Magazine(int i, string t, string a, int y, int n, bool v)
    : MediaItem(i, move(t), move(a), y, v), issueNumber(n)
{
    if (n <= 0)
        throw invalid_argument("Issue number must be positive");
}
int Magazine::getIssueNumber() const
{
    return issueNumber;
}
void Magazine::setIssueNumber(int v)
{
    if (v <= 0)
        throw invalid_argument("Issue number must be positive");
    issueNumber = v;
}
string Magazine::getType() const
{
    return "Magazine";
}
string Magazine::getSpecificData() const
{
    return "issue=" + to_string(issueNumber);
}
