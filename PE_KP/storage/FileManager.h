#pragma once
#include "../models/MediaItem.h"
#include <memory>
#include <string>
#include <vector>
#ifndef MEDIA_VAULT_DATA_FILE
#define MEDIA_VAULT_DATA_FILE "data/library.txt"
#endif
class FileManager
{
  public:
    FileManager();
    explicit FileManager(std::string path);
    const std::string &getPath() const noexcept;
    void setPath(const std::string &path);
    std::vector<std::shared_ptr<MediaItem>> load() const;
    bool save(const std::vector<std::shared_ptr<MediaItem>> &) const;

  private:
    std::string path;
};
