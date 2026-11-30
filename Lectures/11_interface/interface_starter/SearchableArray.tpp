#include "SearchableArray.hpp"

template <typename T>
bool SearchableArray<T>::search(T value)
{
  // SearchableArray can use public methods from SafeArray, e.g., get_size()
  for (int i = 0; i < SafeArray<T>::get_size(); i++)
  {
    if (SafeArray<T>::get(i) == value)
    {
      return true;
    }
  }
  return false;
}