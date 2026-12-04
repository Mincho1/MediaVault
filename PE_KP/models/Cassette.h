#pragma once
#include "MediaItem.h"
class Cassette : public MediaItem
{
  public:
    Cassette();
    Cassette(int, std::string, std::string, int, int, bool = true);
    int getDuration() const;
    void setDuration(int);
    std::string getType() const override;
    std::string getSpecificData() const override;

  private:
    int duration;
};
