#include "stdafx.h"
#include "ListAllComPort.h"

class AutoCloseRegKey
{
public:
  AutoCloseRegKey(HKEY h_key) : h_key_(h_key) { /* do nothing */ }

  ~AutoCloseRegKey() 
  {
	if (h_key_ != NULL) 
	{
		RegCloseKey(h_key_);
	}
  }

private:
  // No copy constructor and assignment operator
  AutoCloseRegKey(const AutoCloseRegKey &auto_close_reg_key) { /* do nothing */ }
  AutoCloseRegKey& operator=(const AutoCloseRegKey &auto_close_reg_key) { return *this; }

  HKEY h_key_{ NULL };
};

bool ListAllComPort::GetCompleteName(std::vector<CString>& all_com_ports)
{
  HKEY h_key;
  long ret_value;
  int  i = 0;
  DWORD name_size;
  TCHAR name[MAX_PATH], sub_key[MAX_PATH];
  unsigned long type, size;

  all_com_ports.clear();

  ret_value = RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), 0, KEY_READ, &h_key);
  if (ret_value != ERROR_SUCCESS) {
    return false;
  }
  AutoCloseRegKey auto_close_reg_key(h_key);

  while (ret_value == ERROR_SUCCESS)
  {
    memset(name, 0, sizeof(name));
    name_size = (sizeof(name) / sizeof(name[0]));
    size = (sizeof(sub_key) / sizeof(sub_key[0]));
    ret_value = RegEnumValue(h_key, i, name, &name_size, NULL, NULL, 0, NULL);
    if (ret_value == ERROR_SUCCESS)
    {
      ret_value = RegQueryValueEx(h_key, name, NULL, &type, (LPBYTE)&(sub_key), &size);
      all_com_ports.push_back(sub_key);
      ++i;
    }
  }

  return true;
}

bool ListAllComPort::GetOnlyPortNumber(std::vector<CString>& all_com_ports)
{
  std::vector<CString> all_com_port_names;
  if (!ListAllComPort::GetCompleteName(all_com_port_names)) {
    return false;
  }

  for (const auto &it : all_com_port_names) {
    all_com_ports.push_back(ListAllComPort::ParsePortNumber(it));
  }

  return true;
}

bool ListAllComPort::GetOnlyPortNumber(std::vector<int>& all_com_ports)
{
  std::vector<CString> all_com_port_numbers;
  if (!ListAllComPort::GetOnlyPortNumber(all_com_port_numbers)) {
    return false;
  }

  for (const auto &it : all_com_port_numbers) {
    all_com_ports.push_back(_ttol(it));
  }

  return true;
}

CString ListAllComPort::ParsePortNumber(const CString & port_name)
{
  static const int kComLength = CString(_T("COM")).GetLength();
  return port_name.Mid(kComLength);
}
