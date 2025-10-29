#include "stdafx.h"
#include "PLCComDetector.h"

#include "../PLCCurrent.h"

// try to name it with a better name
class RadarPlcCommunicatorHelper
{
public:
  ~RadarPlcCommunicatorHelper() {
    plc_communicator_.Exit();
  }

  PLCCurrent& GetPlcCommunicator() {
    return plc_communicator_;
  }

private:
  PLCCurrent plc_communicator_;
};

RadarPlcComPortDetector::RadarPlcComPortDetector()
{
  // do nothing
}

RadarPlcComPortDetector::~RadarPlcComPortDetector()
{
  // do nothing
}

bool RadarPlcComPortDetector::DoIsComPortMatched(const CString & port_number)
{
  CommunicatorHelper<PLCCurrent> plc_helper;

  if (!plc_helper.GetCommunicator().Init(_ttoi(port_number))) {
    return false;
  }

  //if (!plc_helper.GetCommunicator().ReqFinishCurrent(FACTORY_PLC_CMD_FINISH)) {
    //return false;
  //}

  return true;
}
