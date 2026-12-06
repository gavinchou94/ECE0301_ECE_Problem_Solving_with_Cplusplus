// This is UniqueArray1.tpp
// Changes from UniqueArray.tpp (starter):
// - Updates the included filenames for Step 1.

#include <stdexcept>

#include "UniqueArray1.hpp"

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