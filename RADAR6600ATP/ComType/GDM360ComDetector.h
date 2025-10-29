#ifndef Radar_GDM360_COM_PORT_DETECTOR_H
#define Radar_GDM360_COM_PORT_DETECTOR_H

#include "ComTypeBase.h"

class RadarGdm360ComPortDetector : public ComPortTypeDetectorBase
{
public:
  RadarGdm360ComPortDetector();
  virtual ~RadarGdm360ComPortDetector();

  // No copy construtor and assignment operator allowed
  RadarGdm360ComPortDetector(const RadarGdm360ComPortDetector &gdm360_com_port_detector) = delete;
  RadarGdm360ComPortDetector& operator=(const RadarGdm360ComPortDetector &gdm360_com_port_detector) = delete;

protected:
  virtual bool DoIsComPortMatched(const CString &port_number) override;

private:
  
};

#endif // end of define "Radar_GDM360_COM_PORT_DETECTOR_H"
