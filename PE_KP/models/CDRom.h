#pragma once
#include "MediaItem.h"
class CDRom : public MediaItem
{
  public:
    CDRom();
    CDRom(int, std::string, std::string, int, double, bool = true);
    double getCapacity() const;
    void setCapacity(double);
    std::string getType() const override;
    std::string getSpecificData() const override;

  private:
    double capacity;
};
