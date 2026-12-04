#include "LibraryManager.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <unordered_set>
using namespace std;

LibraryManager::LibraryManager() = default;
LibraryManager::LibraryManager(vector<shared_ptr<MediaItem>> initialItems)
{
    replace(move(initialItems));
}

namespace
{
string lower(string s)
{
    transform(s.begin(),
                   s.end(),
                   s.begin(),
                   [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}
} // namespace
bool LibraryManager::add(shared_ptr<MediaItem> p)
{
    if (!p || p->getId() <= 0 || findById(p->getId()))
        return false;
    items.push_back(move(p));
    return true;
}
const vector<shared_ptr<MediaItem>> &LibraryManager::getItems() const
{
    return items;
}
MediaItem *LibraryManager::findById(int id) const
{
    auto i =
        find_if(items.begin(), items.end(), [=](const auto &p) { return p->getId() == id; });
    return i == items.end() ? nullptr : i->get();
}
vector<shared_ptr<MediaItem>> LibraryManager::searchTitle(const string &q) const
{
    vector<shared_ptr<MediaItem>> r;
    auto x = lower(q);
    copy_if(items.begin(),
                 items.end(),
                 back_inserter(r),
                 [&](const auto &p) { return lower(p->getTitle()).find(x) != string::npos; });
    return r;
}
vector<shared_ptr<MediaItem>> LibraryManager::searchAuthor(const string &q) const
{
    vector<shared_ptr<MediaItem>> r;
    auto x = lower(q);
    copy_if(items.begin(),
                 items.end(),
                 back_inserter(r),
                 [&](const auto &p) { return lower(p->getAuthor()).find(x) != string::npos; });
    return r;
}
vector<shared_ptr<MediaItem>> LibraryManager::searchAvailability(bool v) const
{
    vector<shared_ptr<MediaItem>> r;
    copy_if(items.begin(),
                 items.end(),
                 back_inserter(r),
                 [=](const auto &p) { return p->isAvailable() == v; });
    return r;
}
vector<shared_ptr<MediaItem>> LibraryManager::searchType(const string &t) const
{
    vector<shared_ptr<MediaItem>> r;
    auto x = lower(t);
    copy_if(items.begin(),
                 items.end(),
                 back_inserter(r),
                 [&](const auto &p) { return lower(p->getType()) == x; });
    return r;
}
void LibraryManager::sortByTitle()
{
    std::sort(items.begin(),
              items.end(),
              [](const auto &a, const auto &b)
              { return lower(a->getTitle()) < lower(b->getTitle()); });
}
void LibraryManager::sortByAuthor()
{
    std::sort(items.begin(),
              items.end(),
              [](const auto &a, const auto &b)
              { return lower(a->getAuthor()) < lower(b->getAuthor()); });
}
bool LibraryManager::erase(int id)
{
    auto n = items.size();
    items.erase(
        remove_if(items.begin(), items.end(), [=](const auto &p) { return p->getId() == id; }),
        items.end());
    return n != items.size();
}
bool LibraryManager::setAvailability(int id, bool v)
{
    auto p = findById(id);
    if (!p)
        return false;
    p->setAvailable(v);
    return true;
}
void LibraryManager::replace(vector<shared_ptr<MediaItem>> v)
{
    unordered_set<int> ids;
    ids.reserve(v.size());

    for (const auto &item : v)
    {
        if (!item || item->getId() <= 0 || !ids.insert(item->getId()).second)
            throw invalid_argument("Replacement library contains a null item or duplicate/invalid ID");
    }

    items = move(v);
}
