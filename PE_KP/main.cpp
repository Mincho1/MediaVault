#include "managers/LibraryManager.h"
#include "models/AudioCD.h"
#include "models/Book.h"
#include "models/CDRom.h"
#include "models/Cassette.h"
#include "models/Magazine.h"
#include "models/VideoCassette.h"
#include "storage/FileManager.h"
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;


namespace
{
struct InputClosed final : exception
{
    InputClosed() = default;
    InputClosed(const InputClosed &) = default;
};
string readLine(const string &prompt)
{
    for (;;)
    {
        cout << prompt;
        string value;
        if (getline(cin, value))
            return value;
        if (cin.eof() || cin.bad())
            throw InputClosed{};
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input error; please try again.\n";
    }
}
string readText(const string &prompt)
{
    for (;;)
    {
        auto value = readLine(prompt);
        if (value.find('|') != string::npos)
        {
            cout << "The | character is reserved; try again.\n";
            continue;
        }
        auto first = value.find_first_not_of(" \t\r\n");
        if (first == string::npos)
        {
            cout << "Value cannot be empty.\n";
            continue;
        }
        return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
    }
}
int readInt(const string &prompt, int low, int high)
{
    for (;;)
    {
        const auto value = readLine(prompt);
        try
        {
            size_t n = 0;
            int parsed = stoi(value, &n);
            if (n == value.size() && parsed >= low && parsed <= high)
                return parsed;
        }
        catch (const exception &)
        {
        }
        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
}
double readDouble(const string &prompt, double low)
{
    for (;;)
    {
        const auto value = readLine(prompt);
        try
        {
            size_t n = 0;
            double parsed = stod(value, &n);
            if (n == value.size() && isfinite(parsed) && parsed > low && parsed <= 100000)
                return parsed;
        }
        catch (const exception &)
        {
        }
        cout << "Enter a finite number greater than " << low << ".\n";
    }
}
void show(const vector<shared_ptr<MediaItem>> &items)
{
    if (items.empty())
    {
        cout << "No matching records.\n";
        return;
    }
    for (const auto &item : items)
        cout << *item << '\n';
}
shared_ptr<MediaItem>
makeItem(int type, int id, const string &title, const string &author, int year)
{
    switch (type)
    {
    case 1:
    {
        const auto isbn = readText("ISBN: ");
        const int pages = readInt("Number of pages: ", 1, 1000000);
        return make_shared<Book>(id, title, author, year, isbn, pages);
    }
    case 2:
        return make_shared<Magazine>(
            id, title, author, year, readInt("Issue number: ", 1, 1000000));
    case 3:
        return make_shared<AudioCD>(
            id, title, author, year, readInt("Number of tracks: ", 1, 10000));
    case 4:
        return make_shared<CDRom>(
            id, title, author, year, readDouble("Storage capacity (GB): ", 0));
    case 5:
        return make_shared<Cassette>(
            id, title, author, year, readInt("Audio duration (minutes): ", 1, 100000));
    default:
        return make_shared<VideoCassette>(
            id, title, author, year, readInt("Video duration (minutes): ", 1, 100000));
    }
}
void searchMenu(const LibraryManager &lib)
{
    cout << "1 ID  2 Title  3 Author  4 Availability  5 Media type\n";
    const int choice = readInt("Search: ", 1, 5);
    if (choice == 1)
    {
        auto p = lib.findById(readInt("ID: ", 1, 1000000000));
        if (p)
            cout << *p << '\n';
        else
            cout << "No record with that ID.\n";
    }
    else if (choice == 2)
        show(lib.searchTitle(readText("Title contains: ")));
    else if (choice == 3)
        show(lib.searchAuthor(readText("Author contains: ")));
    else if (choice == 4)
        show(lib.searchAvailability(readInt("1 Available, 2 Borrowed: ", 1, 2) == 1));
    else
    {
        cout << "1 Book 2 Magazine 3 AudioCD 4 CDRom 5 Cassette 6 VideoCassette\n";
        int t = readInt("Type: ", 1, 6);
        const char *names[] = {"Book", "Magazine", "AudioCD", "CDRom", "Cassette", "VideoCassette"};
        show(lib.searchType(names[t - 1]));
    }
}
bool save(LibraryManager &lib, FileManager &files)
{
    if (files.save(lib.getItems()))
        return true;
    cout << "Save failed; the in-memory change was rolled back and the previous data file was "
                 "preserved.\n";
    return false;
}
void run(LibraryManager &lib, FileManager &files)
{
    bool running = true;
    while (running)
    {
        cout << "\n=== MediaVault ===\n1 Add a media item\n2 Display all media items\n3 "
                     "Search media items\n4 Sort media items\n5 Change availability status\n6 "
                     "Delete a media item\n0 Exit\n";
        switch (readInt("Select: ", 0, 6))
        {
        case 1:
        {
            cout << "1 Book 2 Magazine 3 AudioCD 4 CDRom 5 Cassette 6 VideoCassette\n";
            int type = readInt("Type: ", 1, 6), id = readInt("Positive unique ID: ", 1, 1000000000);
            if (lib.findById(id))
            {
                cout << "That ID already exists.\n";
                break;
            }
            try
            {
                auto title = readText("Title: "), author = readText("Author/creator: ");
                int year = readInt("Publication year (0-9999): ", 0, 9999);
                auto item = makeItem(type, id, title, author, year);
                if (!lib.add(item))
                {
                    cout << "Could not add item; duplicate ID.\n";
                    break;
                }
                if (save(lib, files))
                    cout << "Item added and saved.\n";
                else
                    lib.erase(id);
            }
            catch (const InputClosed &)
            {
                throw;
            }
            catch (const exception &e)
            {
                cout << "Media item was not created: " << e.what() << '\n';
            }
            break;
        }
        case 2:
            show(lib.getItems());
            break;
        case 3:
            searchMenu(lib);
            break;
        case 4:
        {
            auto old = lib.getItems();
            if (readInt("Sort by: 1 Title, 2 Author: ", 1, 2) == 1)
                lib.sortByTitle();
            else
                lib.sortByAuthor();

            if (save(lib, files))
                show(lib.getItems());
            else
            {
                lib.replace(move(old));
                show(lib.getItems());
            }
            break;
        }
        case 5:
        {
            int id = readInt("ID: ", 1, 1000000000);
            auto item = lib.findById(id);
            if (!item)
            {
                cout << "No record with that ID.\n";
                break;
            }
            bool old = item->isAvailable(),
                 requested = readInt("1 Available, 2 Borrowed: ", 1, 2) == 1;
            if (!lib.setAvailability(id, requested))
                cout << "Could not update availability.\n";
            else if (save(lib, files))
                cout << "Availability updated and saved.\n";
            else
                item->setAvailable(old);
            break;
        }
        case 6:
        {
            auto old = lib.getItems();
            int id = readInt("ID to delete: ", 1, 1000000000);
            if (!lib.erase(id))
            {
                cout << "No record with that ID.\n";
                break;
            }
            if (save(lib, files))
                cout << "Record deleted and saved.\n";
            else
                lib.replace(old);
            break;
        }
        case 0:
            running = false;
            break;
        }
    }
}
} // namespace
int main()
{
    LibraryManager library;
    FileManager files;
    library.replace(files.load());
    cout << "MediaVault: " << library.getItems().size() << " record(s) loaded.\n";
    try
    {
        run(library, files);
    }
    catch (const InputClosed &)
    {
        cout << "\nInput stream closed; exiting safely.\n";
    }
    return 0;
}
