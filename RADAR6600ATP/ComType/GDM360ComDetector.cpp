#include "stdafx.h"
#include "GDM360ComDetector.h"

#include "../GDM360Command.h"

// try to name it with a better name
class Gdm360CommunicatorHelper
{
public:
  ~Gdm360CommunicatorHelper() {
    gdm360_communicator_.Exit();
  }

  GDM360Command& GetGDM360Communicator() {
    return gdm360_communicator_;
  }

private:
  GDM360Command gdm360_communicator_;
};

RadarGdm360ComPortDetector::RadarGdm360ComPortDetector()
{
  // do nothing
}

RadarGdm360ComPortDetector::~RadarGdm360ComPortDetector()
{
  // do nothing
}

bool RadarGdm360ComPortDetector::DoIsComPortMatched(const CString & port_number)
{
  CommunicatorHelper<GDM360Command> gdm360_helper;

  if (!gdm360_helper.GetCommunicator().Init(_ttoi(port_number))) {
    return false;
  }

  gdm360_helper.GetCommunicator().SetMeterNum(ACTIVE_CURRENT_METER);
  const double kCurrentMax = 9999.0;
  const double kCurrentMin = 0.0;
  gdm360_helper.GetCommunicator().SetRoughRange(kCurrentMin, kCurrentMax);

  double current_value = 0.0;
  if (!gdm360_helper.GetCommunicator().ReadComPort(current_value)) {
    return false;
  }

  return true;
}
