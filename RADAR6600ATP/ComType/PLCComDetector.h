#ifndef Radar_PLC_COM_PORT_DETECTOR_H
#define Radar_PLC_COM_PORT_DETECTOR_H

#include "ComTypeBase.h"

class RadarPlcComPortDetector : public ComPortTypeDetectorBase
{
public:
  RadarPlcComPortDetector();
  virtual ~RadarPlcComPortDetector();

  // No copy construtor and assignment operator allowed
  RadarPlcComPortDetector(const RadarPlcComPortDetector &plc_com_port_detector) = delete;
  RadarPlcComPortDetector& operator=(const RadarPlcComPortDetector &plc_com_port_detector) = delete;

protected:
  virtual bool DoIsComPortMatched(const CString &port_number) override;

private:

};

#endif // end of define "Radar_PLC_COM_PORT_DETECTOR_H"
