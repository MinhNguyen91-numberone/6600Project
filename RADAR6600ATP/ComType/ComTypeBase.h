#ifndef COM_PORT_TYPE_DETECTOR_BASE_H
#define COM_PORT_TYPE_DETECTOR_BASE_H

#include <atlstr.h>

class ComPortTypeDetectorBase
{
public:
  ComPortTypeDetectorBase();
  virtual ~ComPortTypeDetectorBase();

  bool IsComPortMatched(const CString &port_number);
  bool IsComPortMatched(int port_number);
  bool IsComPortMatched(LPCWSTR port_number);

protected:
  virtual bool DoIsComPortMatched(const CString &port_number) = 0;
};

// try to name it with a better name
template<typename Communicator>
class CommunicatorHelper
{
public:
  ~CommunicatorHelper() {
    communicator_.Exit();
  }

  Communicator& GetCommunicator() {
    return communicator_;
  }

private:
  Communicator communicator_;
};

#endif // end of define "COM_PORT_TYPE_DETECTOR_BASE_H"
