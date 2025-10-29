#include "stdafx.h"
#include "ATComDetector.h"

#include "../PC2MCUlib.h"

// try to name it with a better name
class AtCommunicatorHelper
{
public:
  ~AtCommunicatorHelper() {
    at_communicator_.Exit();
  }

  PC2MCUlib& GetAtCommunicator() {
    return at_communicator_;
  }

private:
  PC2MCUlib at_communicator_;
};

RadarAtComPortDetector::RadarAtComPortDetector()
{
  // do nothing
}

RadarAtComPortDetector::~RadarAtComPortDetector()
{
  // do nothing
}

bool RadarAtComPortDetector::DoIsComPortMatched(const CString & port_number)
{
  CommunicatorHelper<PC2MCUlib> at_helper;

  if (!at_helper.GetCommunicator().Init(_ttoi(port_number))) {
    return false;
  }

  at_helper.GetCommunicator().EnterCmdMode(); // No matter what value it returns, it doesnt' affect the detection.

  CString mcu_version;
  at_helper.GetCommunicator().GetMCUVer(ECU_FW_CHECK_CMD, mcu_version);
  if (mcu_version.IsEmpty()) {
    return false;
  }

  return true;
}
