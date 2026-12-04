#pragma once
#include "../models/MediaItem.h"
#include <memory>
#include <vector>
class LibraryManager
{
  public:
    LibraryManager();
    explicit LibraryManager(std::vector<std::shared_ptr<MediaItem>> initialItems);
    bool add(std::shared_ptr<MediaItem>);
    const std::vector<std::shared_ptr<MediaItem>> &getItems() const;
    MediaItem *findById(int) const;
    std::vector<std::shared_ptr<MediaItem>> searchTitle(const std::string &) const;
    std::vector<std::shared_ptr<MediaItem>> searchAuthor(const std::string &) const;
    std::vector<std::shared_ptr<MediaItem>> searchAvailability(bool) const;
    std::vector<std::shared_ptr<MediaItem>> searchType(const std::string &) const;
    void sortByTitle();
    void sortByAuthor();
    bool erase(int);
    bool setAvailability(int, bool);
    void replace(std::vector<std::shared_ptr<MediaItem>>);

  private:
    std::vector<std::shared_ptr<MediaItem>> items;
};
