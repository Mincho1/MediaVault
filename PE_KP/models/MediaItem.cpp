#include "MediaItem.h"
#include <ostream>
#include <stdexcept>
#include <utility>
using namespace std;

namespace
{
void require(bool ok, const char *message)
{
    if (!ok)
        throw invalid_argument(message);
}
bool nonBlank(const string &value)
{
    return value.find_first_not_of(" \t\r\n") != string::npos &&
           value.find_first_of("|\r\n") == string::npos && value.find('\0') == string::npos;
}
} // namespace
MediaItem::MediaItem()
    : id(1), title("Untitled"), author("Unknown"), publicationYear(2000), available(true)
{
}
MediaItem::MediaItem(int i, string t, string a, int y, bool v)
    : id(i), title(move(t)), author(move(a)), publicationYear(y), available(v)
{
    require(id > 0, "Media ID must be positive");
    require(nonBlank(title), "Title must be non-empty and cannot contain |, CR, or LF");
    require(nonBlank(author), "Author must be non-empty and cannot contain |, CR, or LF");
    require(publicationYear >= 0 && publicationYear <= 9999, "Publication year is out of range");
}
int MediaItem::getId() const
{
    return id;
}
void MediaItem::setId(int v)
{
    require(v > 0, "Media ID must be positive");
    id = v;
}
const string &MediaItem::getTitle() const
{
    return title;
}
void MediaItem::setTitle(const string &v)
{
    require(nonBlank(v), "Title must be non-empty and cannot contain |, CR, or LF");
    title = v;
}
const string &MediaItem::getAuthor() const
{
    return author;
}
void MediaItem::setAuthor(const string &v)
{
    require(nonBlank(v), "Author must be non-empty and cannot contain |, CR, or LF");
    author = v;
}
int MediaItem::getPublicationYear() const
{
    return publicationYear;
}
void MediaItem::setPublicationYear(int v)
{
    require(v >= 0 && v <= 9999, "Publication year is out of range");
    publicationYear = v;
}
bool MediaItem::isAvailable() const
{
    return available;
}
void MediaItem::setAvailable(bool v)
{
    available = v;
}
void MediaItem::display(ostream &o) const
{
    o << '[' << getType() << "] ID " << id << " | " << title << " | " << author << " | "
      << publicationYear << " | " << (available ? "Available" : "Borrowed") << " | "
      << getSpecificData();
}
ostream &operator<<(ostream &o, const MediaItem &i)
{
    i.display(o);
    return o;
}
