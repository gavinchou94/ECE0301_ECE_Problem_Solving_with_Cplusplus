// This is SearchableArray1.cpp
// Changes from SearchableArray.cpp (starter):
// - Qualifies inherited method calls with SafeArray<int>::.

#include "SearchableArray1.hpp"

bool SearchableArray::search(int value)
{
  // SearchableArray can use public methods from SafeArray, e.g., get_size()
  for (int i = 0; i < SafeArray<int>::get_size(); i++)
  {
    if (SafeArray<int>::get(i) == value)
    {
      return true;
    }
  }
  return false;
}