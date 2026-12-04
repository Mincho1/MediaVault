#pragma once
#include "MediaItem.h"
class VideoCassette : public MediaItem
{
  public:
    VideoCassette();
    VideoCassette(int, std::string, std::string, int, int, bool = true);
    int getDuration() const;
    void setDuration(int);
    std::string getType() const override;
    std::string getSpecificData() const override;

  private:
    int duration;
};
