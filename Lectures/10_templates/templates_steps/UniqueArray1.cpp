// This is UniqueArray1.cpp
// Changes from UniqueArray.cpp (starter):
// - Qualifies inherited method calls with SafeArray<int>::.

#include <stdexcept>

#include "UniqueArray1.hpp"

void UniqueArray::set(int index, int val)
{
  for (int i = 0; i < SafeArray<int>::get_size(); i++)
  {
    if (SafeArray<int>::get(i) == val) // if SafeArray attribute is "protected", can directly use dataptr[i] as well
    {
      throw std::logic_error("Duplicate value");
    }
  }
  SafeArray<int>::set(index, val);
  // set(index, val) here would recurse forever: lookup finds UniqueArray::set first
}