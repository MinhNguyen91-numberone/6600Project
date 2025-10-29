#ifndef Radar_AT_COM_PORT_DETECTOR_H
#define Radar_AT_COM_PORT_DETECTOR_H

#include "ComTypeBase.h"

class RadarAtComPortDetector : public ComPortTypeDetectorBase
{
public:
  RadarAtComPortDetector();
  virtual ~RadarAtComPortDetector();

  // No copy construtor and assignment operator allowed
  RadarAtComPortDetector(const RadarAtComPortDetector &Radar_com_port_detector) = delete;
  RadarAtComPortDetector& operator=(const RadarAtComPortDetector &Radar_com_port_detector) = delete;

protected:
  virtual bool DoIsComPortMatched(const CString &port_number) override;

private:
  
};

#endif // end of define "Radar_AT_COM_PORT_DETECTOR_H"
