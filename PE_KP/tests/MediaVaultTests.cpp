#include "managers/LibraryManager.h"
#include "models/AudioCD.h"
#include "models/Book.h"
#include "models/CDRom.h"
#include "models/Cassette.h"
#include "models/Magazine.h"
#include "models/VideoCassette.h"
#include "storage/FileManager.h"
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>
using namespace std;

namespace
{
class ProbeItem final : public MediaItem
{
  public:
    ProbeItem() : MediaItem()
    {
    }
    ProbeItem(int id, string title, string author, int year)
        : MediaItem(id, move(title), move(author), year)
    {
    }
    string getType() const override
    {
        return "ProbeItem";
    }
    string getSpecificData() const override
    {
        return "probe=1";
    }
};

template <typename T, typename = void> struct HasPublicSetId : false_type
{
};
template <typename T>
struct HasPublicSetId<T, void_t<decltype(declval<T &>().setId(1))>> : true_type
{
};
static_assert(!HasPublicSetId<MediaItem>::value, "Media IDs must not be publicly mutable");

void check(bool condition, const string &message)
{
    if (!condition)
        throw runtime_error(message);
}
template <typename Function> void expectInvalid(Function function, const string &message)
{
    bool threw = false;
    try
    {
        function();
    }
    catch (const invalid_argument &)
    {
        threw = true;
    }
    check(threw, message);
}
string readAll(const filesystem::path &path)
{
    ifstream input(path, ios::binary);
    return string((istreambuf_iterator<char>(input)), istreambuf_iterator<char>());
}
class TestDirectory
{
  public:
    TestDirectory()
    {
        const auto ticks = chrono::steady_clock::now().time_since_epoch().count();
        path = filesystem::temp_directory_path() / ("MediaVaultTests-" + to_string(ticks));
        filesystem::create_directories(path);
    }
    ~TestDirectory()
    {
        error_code error;
        filesystem::remove_all(path, error);
    }
    const filesystem::path &getPath() const
    {
        return path;
    }

  private:
    filesystem::path path;
};

void testConstructorsAndSetters()
{
    expectInvalid([] { ProbeItem(0, "Title", "Author", 2020); }, "base rejects non-positive ID");
    expectInvalid([] { ProbeItem(1, "bad\ntitle", "Author", 2020); }, "base rejects LF in title");
    expectInvalid([] { ProbeItem(1, "bad\rauthor", "Author", 2020); }, "base rejects CR in title");
    expectInvalid([] { ProbeItem(1, "Title", "bad\nauthor", 2020); }, "base rejects LF in author");
    expectInvalid([] { ProbeItem(1, "Title", "bad\rauthor", 2020); }, "base rejects CR in author");
    expectInvalid([] { ProbeItem(1, "Title", "Author", -1); }, "base rejects negative year");

    expectInvalid([] { Book(1, "Title", "Author", 2020, "bad\nISBN", 10); }, "Book rejects LF in ISBN");
    expectInvalid([] { Book(1, "Title", "Author", 2020, "bad\rISBN", 10); }, "Book rejects CR in ISBN");
    expectInvalid([] { Book(1, "Title", "Author", 2020, "ISBN", 0); }, "Book rejects zero pages");
    expectInvalid([] { Magazine(1, "Title", "Author", 2020, 0); }, "Magazine rejects zero issue");
    expectInvalid([] { AudioCD(1, "Title", "Author", 2020, 0); }, "AudioCD rejects zero tracks");
    expectInvalid([] { CDRom(1, "Title", "Author", 2020, 0.0); }, "CDRom rejects zero capacity");
    expectInvalid([] { CDRom(1, "Title", "Author", 2020, -1.0); }, "CDRom rejects negative capacity");
    expectInvalid([] { CDRom(1, "Title", "Author", 2020, numeric_limits<double>::infinity()); },
                  "CDRom rejects infinite capacity");
    expectInvalid([] { Cassette(1, "Title", "Author", 2020, 0); }, "Cassette rejects zero duration");
    expectInvalid([] { VideoCassette(1, "Title", "Author", 2020, 0); }, "VideoCassette rejects zero duration");

    ProbeItem base;
    expectInvalid([&] { base.setTitle("line\nbreak"); }, "title setter rejects LF");
    expectInvalid([&] { base.setTitle("line\rbreak"); }, "title setter rejects CR");
    expectInvalid([&] { base.setAuthor("line\nbreak"); }, "author setter rejects LF");
    expectInvalid([&] { base.setAuthor("line\rbreak"); }, "author setter rejects CR");
    expectInvalid([&] { base.setPublicationYear(-1); }, "year setter rejects negatives");
    check(base.getTitle() == "Untitled" && base.getAuthor() == "Unknown" &&
              base.getPublicationYear() == 2000,
          "failed base setters leave values unchanged");

    Book book;
    expectInvalid([&] { book.setIsbn("bad\nISBN"); }, "ISBN setter rejects LF");
    expectInvalid([&] { book.setIsbn("bad\rISBN"); }, "ISBN setter rejects CR");
    expectInvalid([&] { book.setPages(0); }, "page setter rejects zero");
    Magazine magazine;
    expectInvalid([&] { magazine.setIssueNumber(0); }, "issue setter rejects zero");
    AudioCD audioCd;
    expectInvalid([&] { audioCd.setTracks(0); }, "tracks setter rejects zero");
    CDRom cdRom;
    expectInvalid([&] { cdRom.setCapacity(0.0); }, "capacity setter rejects zero");
    expectInvalid([&] { cdRom.setCapacity(numeric_limits<double>::quiet_NaN()); }, "capacity setter rejects NaN");
    Cassette cassette;
    expectInvalid([&] { cassette.setDuration(0); }, "cassette setter rejects zero");
    VideoCassette videoCassette;
    expectInvalid([&] { videoCassette.setDuration(0); }, "video setter rejects zero");

    FileManager files("initial-library.txt");
    check(files.getPath() == "initial-library.txt", "FileManager getter returns configured path");
    files.setPath("changed-library.txt");
    check(files.getPath() == "changed-library.txt", "FileManager accepts valid path");
    expectInvalid([&] { files.setPath(""); }, "path setter rejects empty path");
    expectInvalid([&] { files.setPath("bad\npath"); }, "path setter rejects LF");
    expectInvalid([&] { files.setPath("bad\rpath"); }, "path setter rejects CR");
    expectInvalid([&] { files.setPath(string("bad\0path", 8)); }, "path setter rejects NUL");
    check(files.getPath() == "changed-library.txt", "failed path updates preserve current path");
    expectInvalid([] { FileManager files(""); }, "FileManager constructor validates path");
}

vector<shared_ptr<MediaItem>> makeItems()
{
    return {make_shared<Book>(1, "Zeta", "Author Z", 2020, "ISBN-1", 200),
            make_shared<Magazine>(2, "Echo", "Author E", 2019, 12),
            make_shared<AudioCD>(3, "Alpha", "Author A", 2001, 10),
            make_shared<CDRom>(4, "Delta", "Author D", 2002, 4.5),
            make_shared<Cassette>(5, "Charlie", "Author C", 2003, 60),
            make_shared<VideoCassette>(6, "Bravo", "Author B", 2004, 90)};
}
void testLibraryOperations()
{
    auto items = makeItems();
    LibraryManager library;
    for (const auto &item : items)
        check(library.add(item), "library adds unique item");
    check(!library.add(items.front()), "library rejects duplicate ID");
    check(library.searchTitle("alp").size() == 1, "search title is case-insensitive");
    check(library.searchAuthor("author d").size() == 1, "search author is case-insensitive");
    check(library.searchAvailability(true).size() == items.size(), "search available records");
    check(library.searchType("cdrom").size() == 1, "search media type");

    library.sortByTitle();
    check(library.getItems().front()->getTitle() == "Alpha", "sort by title");
    library.sortByAuthor();
    check(library.getItems().front()->getAuthor() == "Author A", "sort by author");
    check(library.setAvailability(4, false), "change availability");
    check(library.searchAvailability(false).size() == 1, "search borrowed records");
    check(library.erase(2), "delete existing record");
    check(!library.erase(2) && library.getItems().size() == 5, "delete is safe for missing record");

    expectInvalid([&] { library.replace({items[0], items[0]}); }, "replace rejects duplicate IDs");
    check(library.getItems().size() == 5, "invalid replacement leaves collection unchanged");
    expectInvalid([&] { LibraryManager invalid({nullptr}); }, "vector constructor rejects null entries");
}
void testFileOperations()
{
    TestDirectory temp;
    const auto libraryPath = temp.getPath() / "library.txt";
    FileManager files(libraryPath.string());
    LibraryManager library(makeItems());
    check(files.save(library.getItems()), "save all media types");

    // New manager and file-manager instances model a fresh application process loading the file.
    FileManager restartedFiles(libraryPath.string());
    LibraryManager restarted(restartedFiles.load());
    check(restarted.getItems().size() == 6, "load all six media types after restart");
    check(restarted.findById(1) && restarted.findById(1)->getType() == "Book", "Book round trip");
    check(restarted.findById(2) && restarted.findById(2)->getType() == "Magazine", "Magazine round trip");
    check(restarted.findById(3) && restarted.findById(3)->getType() == "AudioCD", "AudioCD round trip");
    check(restarted.findById(4) && restarted.findById(4)->getType() == "CDRom", "CDRom round trip");
    check(restarted.findById(5) && restarted.findById(5)->getType() == "Cassette", "Cassette round trip");
    check(restarted.findById(6) && restarted.findById(6)->getType() == "VideoCassette", "VideoCassette round trip");

    const auto tinyCapacityPath = temp.getPath() / "tiny-capacity.txt";
    auto tinyCapacity = make_shared<CDRom>(70, "Tiny", "Test", 2024, 1.0e-10);
    FileManager tinyCapacityFile(tinyCapacityPath.string());
    check(tinyCapacityFile.save({tinyCapacity}), "save small positive CD-ROM capacity");
    const auto tinyLoaded = tinyCapacityFile.load();
    check(tinyLoaded.size() == 1 &&
              dynamic_pointer_cast<CDRom>(tinyLoaded.front())->getCapacity() == 1.0e-10,
          "CD-ROM serialization preserves small positive capacity");

    const string before = readAll(libraryPath);
    auto unsupported = make_shared<ProbeItem>(99, "Probe", "Test", 2020);
    check(!files.save({unsupported}), "unsupported item cannot be serialized");
    check(readAll(libraryPath) == before, "failed serialization preserves existing file");
    check(!files.save({nullptr}), "null item cannot be serialized");
    check(readAll(libraryPath) == before, "null item save preserves existing file");

    const auto corruptPath = temp.getPath() / "corrupt.txt";
    {
        ofstream output(corruptPath, ios::binary);
        output << "Book|1|Valid|Author|2020|1|ISBN-OK|100\n"
               << "Book|1|Duplicate|Author|2020|1|ISBN-DUP|100\n"
               << "Book|2|Bad\rTitle|Author|2020|1|ISBN-CR|100\n"
               << "CDRom|3|Zero|Author|2020|1|0\n"
               << "AudioCD|4|Trailing|Author|2020|1|12junk\n"
               << "Unknown|5|Unsupported|Author|2020|1|value\n";
    }
    FileManager corrupt(corruptPath.string());
    const auto validRecords = corrupt.load();
    check(validRecords.size() == 1 && validRecords.front()->getTitle() == "Valid",
          "loader skips duplicate and malformed records");

    const auto protectedPath = temp.getPath() / "protected.txt";
    {
        ofstream output(protectedPath, ios::binary);
        output << "Magazine|77|Preserved|Writer|2000|1|12\n";
    }
    const filesystem::path blockedTemp(protectedPath.string() + ".tmp");
    filesystem::create_directory(blockedTemp);
    {
        ofstream marker(blockedTemp / "marker.txt");
        marker << "keep";
    }
    const string previousData = readAll(protectedPath);
    FileManager failing(protectedPath.string());
    check(!failing.save(makeItems()), "simulated temporary-file open failure is reported");
    check(readAll(protectedPath) == previousData, "failed save preserves previous data");
    check(filesystem::exists(blockedTemp / "marker.txt"), "failed save leaves conflicting path intact");
}

const filesystem::path &persistencePath()
{
    static const filesystem::path path =
        filesystem::temp_directory_path() / "MediaVault-CTest-Persistence.txt";
    return path;
}
void persistenceWrite()
{
    error_code error;
    filesystem::remove(persistencePath(), error);
    FileManager files(persistencePath().string());
    LibraryManager library;
    check(library.add(make_shared<Book>(701, "Persisted", "Test Author", 2024, "ISBN-701", 321)),
          "persistence writer adds record");
    check(files.save(library.getItems()), "persistence writer saves record");
}
void persistenceRead()
{
    FileManager files(persistencePath().string());
    LibraryManager library(files.load());
    const auto item = library.findById(701);
    check(item && item->getTitle() == "Persisted", "separate process reloads saved record");
    error_code error;
    filesystem::remove(persistencePath(), error);
}
} // namespace

int main(int argc, char **argv)
{
    try
    {
        if (argc == 2 && string(argv[1]) == "--persistence-write")
        {
            persistenceWrite();
            return 0;
        }
        if (argc == 2 && string(argv[1]) == "--persistence-read")
        {
            persistenceRead();
            return 0;
        }
        if (argc != 1)
            throw runtime_error("Unknown test mode");

        testConstructorsAndSetters();
        testLibraryOperations();
        testFileOperations();
        cout << "MediaVault unit tests passed.\n";
        return 0;
    }
    catch (const exception &error)
    {
        cerr << "MediaVault test failure: " << error.what() << '\n';
        return 1;
    }
}