// This is UniqueArray2.tpp
// Changes from UniqueArray1.cpp:
// - Adds template definitions and qualifies inherited method calls with SafeArray<T>::.

#include <stdexcept>

#include "UniqueArray2.hpp"

template <typename T>
void UniqueArray<T>::set(int index, T val)
{
  for (int i = 0; i < SafeArray<T>::get_size(); i++)
  {
    if (SafeArray<T>::get(i) == val) // if SafeArray attribute is "protected", can directly use dataptr[i] as well
    {
      throw std::logic_error("Duplicate value");
    }
  }
  SafeArray<T>::set(index, val);
  // set(index, val) here would recurse forever: lookup finds UniqueArray::set first
}