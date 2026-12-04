#pragma once
#include "MediaItem.h"
class Magazine : public MediaItem
{
  public:
    Magazine();
    Magazine(int, std::string, std::string, int, int, bool = true);
    int getIssueNumber() const;
    void setIssueNumber(int);
    std::string getType() const override;
    std::string getSpecificData() const override;

  private:
    int issueNumber;
};
