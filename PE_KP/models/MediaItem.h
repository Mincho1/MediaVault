#pragma once
#include <iosfwd>
#include <string>

class MediaItem
{
  public:
    MediaItem();
    MediaItem(
        int id, std::string title, std::string author, int publicationYear, bool available = true);
    virtual ~MediaItem() = default;
    int getId() const;

    const std::string &getTitle() const;
    void setTitle(const std::string &value);
    const std::string &getAuthor() const;
    void setAuthor(const std::string &value);
    int getPublicationYear() const;
    void setPublicationYear(int value);
    bool isAvailable() const;
    void setAvailable(bool value);
    virtual std::string getType() const = 0;
    virtual std::string getSpecificData() const = 0;
    virtual void display(std::ostream &out) const;

  private:
    friend class LibraryManager;
    void setId(int value);
    int id;
    std::string title, author;
    int publicationYear;
    bool available;
};
std::ostream &operator<<(std::ostream &out, const MediaItem &item);
