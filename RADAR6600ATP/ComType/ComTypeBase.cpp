#include "stdafx.h"

#include "ComTypeBase.h"

ComPortTypeDetectorBase::ComPortTypeDetectorBase()
{
  // do nothing
}

ComPortTypeDetectorBase::~ComPortTypeDetectorBase()
{
  // do nothing
}

bool ComPortTypeDetectorBase::IsComPortMatched(const CString & port_number)
{
  return DoIsComPortMatched(port_number);
}

bool ComPortTypeDetectorBase::IsComPortMatched(int port_number)
{
  CString port_number_string;

  port_number_string.Format(L"%d", port_number);

  return DoIsComPortMatched(port_number_string);
}

bool ComPortTypeDetectorBase::IsComPortMatched(LPCWSTR port_number)
{
  CString port_number_string(port_number);

  return DoIsComPortMatched(port_number_string);
}
