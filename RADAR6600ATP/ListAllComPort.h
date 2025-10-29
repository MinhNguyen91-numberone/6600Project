#ifndef LIST_ALL_COM_PORT_H
#define LIST_ALL_COM_PORT_H

#include <atlstr.h>

#include <vector>

class ListAllComPort
{
public:
  static bool GetCompleteName(std::vector<CString> &all_com_ports);
  static bool GetOnlyPortNumber(std::vector<CString> &all_com_ports);
  static bool GetOnlyPortNumber(std::vector<int> &all_com_ports);

protected:
  static CString ParsePortNumber(const CString &port_name);
};

#endif // end of define "LIST_ALL_COM_PORT_H"
