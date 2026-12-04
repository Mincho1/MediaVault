#include "FileManager.h"
#include "../models/AudioCD.h"
#include "../models/Book.h"
#include "../models/CDRom.h"
#include "../models/Cassette.h"
#include "../models/Magazine.h"
#include "../models/VideoCassette.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

FileManager::FileManager() : FileManager(MEDIA_VAULT_DATA_FILE)
{
}
namespace
{
bool hasNoTrailingData(istringstream &stream)
{
    stream >> ws;
    return stream.eof();
}
bool validTextField(const string &value)
{
    return !value.empty() && value.find_first_not_of(" \t\r\n") != string::npos &&
           value.find_first_of("|\r\n") == string::npos && value.find('\0') == string::npos;
}
bool validPath(const string &value)
{
    return !value.empty() && value.find_first_of("\r\n") == string::npos &&
           value.find('\0') == string::npos;
}
string serializeItem(const shared_ptr<MediaItem> &item)
{
    if (!item)
        throw invalid_argument("Cannot save a null media item");

    const string type = item->getType();
    const auto &title = item->getTitle();
    const auto &author = item->getAuthor();
    const int id = item->getId();
    const int year = item->getPublicationYear();
    if (!validTextField(type) || !validTextField(title) || !validTextField(author) || id <= 0 ||
        year < 0 || year > 9999)
        throw invalid_argument("Media item contains invalid common fields");

    string extra;
    if (const auto book = dynamic_pointer_cast<Book>(item))
    {
        const string &isbn = book->getIsbn();
        const int pages = book->getPages();
        const string expected = "ISBN=" + isbn + ", pages=" + to_string(pages);
        if (type != "Book" || !validTextField(isbn) || pages <= 0 ||
            item->getSpecificData() != expected)
            throw invalid_argument("Book contains invalid or inconsistent serialized fields");
        extra = isbn + "|" + to_string(pages);
    }
    else if (const auto magazine = dynamic_pointer_cast<Magazine>(item))
    {
        const int issue = magazine->getIssueNumber();
        if (type != "Magazine" || issue <= 0 ||
            item->getSpecificData() != "issue=" + to_string(issue))
            throw invalid_argument("Magazine contains invalid or inconsistent serialized fields");
        extra = to_string(issue);
    }
    else if (const auto audioCd = dynamic_pointer_cast<AudioCD>(item))
    {
        const int tracks = audioCd->getTracks();
        if (type != "AudioCD" || tracks <= 0 ||
            item->getSpecificData() != "tracks=" + to_string(tracks))
            throw invalid_argument("Audio CD contains invalid or inconsistent serialized fields");
        extra = to_string(tracks);
    }
    else if (const auto cdRom = dynamic_pointer_cast<CDRom>(item))
    {
        const double capacity = cdRom->getCapacity();
        if (type != "CDRom" || !isfinite(capacity) || capacity <= 0 ||
            item->getSpecificData() != "capacityGB=" + to_string(capacity))
            throw invalid_argument("CD-ROM contains invalid or inconsistent serialized fields");
        ostringstream capacityText;
        capacityText.imbue(locale::classic());
        capacityText << setprecision(numeric_limits<double>::max_digits10) << capacity;
        extra = capacityText.str();
    }
    else if (const auto cassette = dynamic_pointer_cast<Cassette>(item))
    {
        const int duration = cassette->getDuration();
        if (type != "Cassette" || duration <= 0 ||
            item->getSpecificData() != "audioMinutes=" + to_string(duration))
            throw invalid_argument("Cassette contains invalid or inconsistent serialized fields");
        extra = to_string(duration);
    }
    else if (const auto videoCassette = dynamic_pointer_cast<VideoCassette>(item))
    {
        const int duration = videoCassette->getDuration();
        if (type != "VideoCassette" || duration <= 0 ||
            item->getSpecificData() != "videoMinutes=" + to_string(duration))
            throw invalid_argument("Video cassette contains invalid or inconsistent serialized fields");
        extra = to_string(duration);
    }
    else
        throw invalid_argument("Unsupported media type cannot be serialized");

    ostringstream record;
    record.imbue(locale::classic());
    record << type << '|' << id << '|' << title << '|' << author << '|' << year << '|'
           << (item->isAvailable() ? 1 : 0) << '|' << extra;
    return record.str();
}
} // namespace

FileManager::FileManager(string p)
{
    setPath(p);
}
const string &FileManager::getPath() const noexcept
{
    return path;
}
void FileManager::setPath(const string &value)
{
    if (!validPath(value))
        throw invalid_argument("Library path must be non-empty and cannot contain CR, LF, or NUL");
    path = value;
}
vector<shared_ptr<MediaItem>> FileManager::load() const
{
    vector<shared_ptr<MediaItem>> items;
    ifstream in(filesystem::u8path(path));
    if (!in)
    {
        error_code ec;
        const bool exists = filesystem::exists(filesystem::u8path(path), ec);
        if (ec)
            cerr << "Cannot inspect library file: " << ec.message()
                 << ". Starting with an empty library.\n";
        else if (exists)
            cerr << "Cannot open library file: " << path << ". Starting with an empty library.\n";
        else
            cerr << "Library file not found: " << path << ". Starting with an empty library.\n";
        return items;
    }
    string line;
    while (getline(in, line))
    {
        try
        {
            istringstream s(line);
            s.imbue(locale::classic());
            string type, title, author, extra;
            int id, year, available;
            if (!getline(s, type, '|') || !(s >> id) || s.get() != '|' ||
                !getline(s, title, '|') || !getline(s, author, '|') || !(s >> year) ||
                s.get() != '|' || !(s >> available) || s.get() != '|' || !getline(s, extra))
                throw runtime_error("malformed fields");
            if (id <= 0 || year < 0 || year > 9999 || (available != 0 && available != 1) ||
                title.empty() || author.empty())
                throw runtime_error("invalid common values");
            istringstream e(extra);
            e.imbue(locale::classic());
            shared_ptr<MediaItem> p;
            if (type == "Book")
            {
                string isbn;
                int n;
                if (!getline(e, isbn, '|') || !(e >> n) || n <= 0 || !hasNoTrailingData(e))
                    throw runtime_error("invalid book data");
                p = make_shared<Book>(id, title, author, year, isbn, n, available != 0);
            }
            else if (type == "Magazine")
            {
                int n;
                if (!(e >> n) || n <= 0 || !hasNoTrailingData(e))
                    throw runtime_error("invalid magazine data");
                p = make_shared<Magazine>(id, title, author, year, n, available != 0);
            }
            else if (type == "AudioCD")
            {
                int n;
                if (!(e >> n) || n <= 0 || !hasNoTrailingData(e))
                    throw runtime_error("invalid audio CD data");
                p = make_shared<AudioCD>(id, title, author, year, n, available != 0);
            }
            else if (type == "CDRom")
            {
                double n;
                if (!(e >> n) || !isfinite(n) || n <= 0 || !hasNoTrailingData(e))
                    throw runtime_error("invalid CD-ROM capacity");
                p = make_shared<CDRom>(id, title, author, year, n, available != 0);
            }
            else if (type == "Cassette")
            {
                int n;
                if (!(e >> n) || n <= 0 || !hasNoTrailingData(e))
                    throw runtime_error("invalid cassette data");
                p = make_shared<Cassette>(id, title, author, year, n, available != 0);
            }
            else if (type == "VideoCassette")
            {
                int n;
                if (!(e >> n) || n <= 0 || !hasNoTrailingData(e))
                    throw runtime_error("invalid video cassette data");
                p = make_shared<VideoCassette>(id, title, author, year, n, available != 0);
            }
            else
                throw runtime_error("unknown media type");
            if (any_of(
                    items.begin(), items.end(), [&](const auto &x) { return x->getId() == id; }))
            {
                cerr << "Skipping duplicate library ID " << id << ".\n";
                continue;
            }
            items.push_back(move(p));
        }
        catch (const exception &e)
        {
            cerr << "Skipping malformed library record: " << e.what() << ".\n";
        }
    }
    if (in.bad())
        cerr << "Error while reading library file: " << path << ".\n";
    return items;
}
bool FileManager::save(const vector<shared_ptr<MediaItem>> &items) const
{
    namespace fs = filesystem;
    const fs::path target = fs::u8path(path);
    fs::path temp = target;
    temp += ".tmp";
    error_code ec;
    try
    {
        if (!target.parent_path().empty())
        {
            fs::create_directories(target.parent_path(), ec);
            if (ec)
            {
                cerr << "Cannot create library directory: " << ec.message() << ".\n";
                return false;
            }
        }
        {
            ofstream out(temp, ios::trunc);
            if (!out.is_open())
            {
                cerr << "Cannot open temporary library file: " << temp.u8string() << ".\n";
                return false;
            }
            for (const auto &item : items)
            {
                out << serializeItem(item) << '\n';
                if (!out)
                {
                    cerr << "Failed while writing temporary library file.\n";
                    out.close();
                    fs::remove(temp, ec);
                    return false;
                }
            }
            out.flush();
            if (!out)
            {
                cerr << "Failed to flush temporary library file.\n";
                out.close();
                fs::remove(temp, ec);
                return false;
            }
            out.close();
            if (out.fail())
            {
                cerr << "Failed to close temporary library file.\n";
                fs::remove(temp, ec);
                return false;
            }
        }
#ifdef _WIN32
        if (!MoveFileExW(
                temp.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        {
            auto code = GetLastError();
            fs::remove(temp, ec);
            cerr << "Cannot replace library file (Windows error " << code << ").\n";
            return false;
        }
#else
        fs::rename(temp, target, ec);
        if (ec)
        {
            const auto message = ec.message();
            fs::remove(temp, ec);
            cerr << "Cannot replace library file: " << message << ".\n";
            return false;
        }
#endif
        return true;
    }
    catch (const fs::filesystem_error &e)
    {
        fs::remove(temp, ec);
        cerr << "Library file operation failed: " << e.what() << ".\n";
        return false;
    }
    catch (const exception &e)
    {
        fs::remove(temp, ec);
        cerr << "Could not save library file: " << e.what() << ".\n";
        return false;
    }
}
