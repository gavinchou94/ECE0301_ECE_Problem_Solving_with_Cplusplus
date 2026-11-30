// This is SearchableArray1.hpp
// Changes from SearchableArray.hpp (starter):
// - Inherits from SafeArray<int> and inherits its constructors.

#ifndef SEARCHABLE_ARRAY_HPP
#define SEARCHABLE_ARRAY_HPP

#include "SafeArray1.hpp"

class SearchableArray : public SafeArray<int> // all public member functions (except constructors) of SafeArray class are inherited
{
public:
  using SafeArray<int>::SafeArray; // this line tells compiler to use constructors from SafeArray
  bool search(int);                // new method just for SearchableArray
};

#endif