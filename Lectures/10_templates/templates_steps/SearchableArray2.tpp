// This is SearchableArray2.tpp
// Changes from SearchableArray1.cpp:
// - Adds template definitions and qualifies inherited method calls with SafeArray<T>::.

#include "SearchableArray2.hpp"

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