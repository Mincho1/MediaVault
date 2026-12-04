#include "Book.h"
#include <stdexcept>
using namespace std;

namespace
{
bool validIsbn(const string &isbn)
{
    return isbn.find_first_not_of(" \t\r\n") != string::npos &&
           isbn.find_first_of("|\r\n") == string::npos && isbn.find('\0') == string::npos;
}
} // namespace

Book::Book() : MediaItem(), isbn("ISBN-UNKNOWN"), pages(1)
{
}
Book::Book(int i, string t, string a, int y, string n, int p, bool v)
    : MediaItem(i, move(t), move(a), y, v), isbn(move(n)), pages(p)
{
    if (!validIsbn(isbn) || pages <= 0)
        throw invalid_argument("Book ISBN must be non-empty and cannot contain |, CR, or LF; page count must be positive");
}
const string &Book::getIsbn() const
{
    return isbn;
}
void Book::setIsbn(const string &v)
{
    if (!validIsbn(v))
        throw invalid_argument("ISBN must be non-empty and cannot contain |, CR, or LF");
    isbn = v;
}
int Book::getPages() const
{
    return pages;
}
void Book::setPages(int v)
{
    if (v <= 0)
        throw invalid_argument("Page count must be positive");
    pages = v;
}
string Book::getType() const
{
    return "Book";
}
string Book::getSpecificData() const
{
    return "ISBN=" + isbn + ", pages=" + to_string(pages);
}
