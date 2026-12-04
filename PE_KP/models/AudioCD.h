#pragma once
#include "MediaItem.h"
class AudioCD : public MediaItem
{
  public:
    AudioCD();
    AudioCD(int, std::string, std::string, int, int, bool = true);
    int getTracks() const;
    void setTracks(int);
    std::string getType() const override;
    std::string getSpecificData() const override;

  private:
    int tracks;
};
