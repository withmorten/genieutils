#ifndef GENIE_QUEUELOCATION_H
#define GENIE_QUEUELOCATION_H
#include "genie/file/ISerializable.h"

namespace genie
{

class QueueLocation : public ISerializable
{
public:
  QueueLocation() = default;
  QueueLocation(int16_t LocationID, int16_t QueueTime, uint8_t ButtonID, int32_t HotKeyID) :
    LocationID(LocationID), QueueTime(QueueTime), button_location(ButtonID), hotkey_id(HotKeyID)
  {
  }

  int16_t LocationID = -1;
  int16_t QueueTime = 0;
  uint8_t button_location = 0;
  int32_t hotkey_id = -1;
};

}

#endif //GENIE_QUEUELOCATION_H
