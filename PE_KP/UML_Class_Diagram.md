```mermaid
classDiagram
    class MediaItem {
        <<abstract>>
        -int id
        -std::string title
        -std::string author
        -int publicationYear
        -bool available
        +MediaItem()
        +MediaItem(int id, std::string title, std::string author, int publicationYear, bool available = true)
        +virtual ~MediaItem()
        +int getId() const
        +const std::string& getTitle() const
        +void setTitle(const std::string& value)
        +const std::string& getAuthor() const
        +void setAuthor(const std::string& value)
        +int getPublicationYear() const
        +void setPublicationYear(int value)
        +bool isAvailable() const
        +void setAvailable(bool value)
        +virtual std::string getType() const = 0
        +virtual std::string getSpecificData() const = 0
        +virtual void display(std::ostream& out) const
        -void setId(int value)
    }
    class Book {
        -std::string isbn
        -int pages
        +Book()
        +Book(int, std::string, std::string, int, std::string, int, bool = true)
        +const std::string& getIsbn() const
        +void setIsbn(const std::string&)
        +int getPages() const
        +void setPages(int)
        +std::string getType() const override
        +std::string getSpecificData() const override
    }
    class Magazine {
        -int issueNumber
        +Magazine()
        +Magazine(int, std::string, std::string, int, int, bool = true)
        +int getIssueNumber() const
        +void setIssueNumber(int)
        +std::string getType() const override
        +std::string getSpecificData() const override
    }
    class AudioCD {
        -int tracks
        +AudioCD()
        +AudioCD(int, std::string, std::string, int, int, bool = true)
        +int getTracks() const
        +void setTracks(int)
        +std::string getType() const override
        +std::string getSpecificData() const override
    }
    class CDRom {
        -double capacity
        +CDRom()
        +CDRom(int, std::string, std::string, int, double, bool = true)
        +double getCapacity() const
        +void setCapacity(double)
        +std::string getType() const override
        +std::string getSpecificData() const override
    }
    class Cassette {
        -int duration
        +Cassette()
        +Cassette(int, std::string, std::string, int, int, bool = true)
        +int getDuration() const
        +void setDuration(int)
        +std::string getType() const override
        +std::string getSpecificData() const override
    }
    class VideoCassette {
        -int duration
        +VideoCassette()
        +VideoCassette(int, std::string, std::string, int, int, bool = true)
        +int getDuration() const
        +void setDuration(int)
        +std::string getType() const override
        +std::string getSpecificData() const override
    }
    class InputClosed {
        +InputClosed()
        +InputClosed(const InputClosed&)
    }
    class std_exception {
        <<external>>
    }
    class LibraryManager {
        +LibraryManager()
        +explicit LibraryManager(std::vector~std::shared_ptr~MediaItem~~ initialItems)
        -std::vector~std::shared_ptr~MediaItem~~ items
        +bool add(std::shared_ptr~MediaItem~)
        +const std::vector~std::shared_ptr~MediaItem~~& getItems() const
        +MediaItem* findById(int) const
        +std::vector~std::shared_ptr~MediaItem~~ searchTitle(const std::string&) const
        +std::vector~std::shared_ptr~MediaItem~~ searchAuthor(const std::string&) const
        +std::vector~std::shared_ptr~MediaItem~~ searchAvailability(bool) const
        +std::vector~std::shared_ptr~MediaItem~~ searchType(const std::string&) const
        +void sortByTitle()
        +void sortByAuthor()
        +bool erase(int)
        +bool setAvailability(int, bool)
        +void replace(std::vector~std::shared_ptr~MediaItem~~)
    }
    class FileManager {
        -std::string path
        +FileManager()
        +explicit FileManager(std::string path)
        +const std::string& getPath() const noexcept
        +void setPath(const std::string& path)
        +std::vector~std::shared_ptr~MediaItem~~ load() const
        +bool save(const std::vector~std::shared_ptr~MediaItem~~&) const
    }
    std_exception <|-- InputClosed
    MediaItem <|-- Book
    MediaItem <|-- Magazine
    MediaItem <|-- AudioCD
    MediaItem <|-- CDRom
    MediaItem <|-- Cassette
    MediaItem <|-- VideoCassette
    LibraryManager "1" --> "0..*" MediaItem : stores shared_ptr items
    FileManager ..> MediaItem : load and save shared_ptr collection
    note for InputClosed "Internal EOF sentinel; derives from std::exception."
    note "Free function (not a class member): std::ostream& operator<<(std::ostream& out, const MediaItem& item)"
```
