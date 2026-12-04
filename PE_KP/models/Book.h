#pragma once
#include "MediaItem.h"
class Book : public MediaItem
{
  public:
    Book();
    Book(int, std::string, std::string, int, std::string, int, bool = true);
    const std::string &getIsbn() const;
    void setIsbn(const std::string &);
    int getPages() const;
    void setPages(int);
    std::string getType() const override;
    std::string getSpecificData() const override;

  private:
    std::string isbn;
    int pages;
};
