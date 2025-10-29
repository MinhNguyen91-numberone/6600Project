#ifndef BYTE_REVERSER_H
#define BYTE_REVERSER_H

#include <utility>

namespace rtk
{

template<typename T>
class ByteOrderReverser
{
public:
  static T Reverse(const T &value) {
    T reverse_result = value;

    unsigned char *byte_begin = reinterpret_cast<unsigned char *>(&reverse_result);
    unsigned char *byte_end = reinterpret_cast<unsigned char *>(&reverse_result + 1);

    while (byte_begin < --byte_end) {
      std::swap(*byte_begin++, *byte_end);
    }

    return reverse_result;
  }
};

} // end of namespace "rtk"

#endif // end of define "BYTE_REVERSER_H"
