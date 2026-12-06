// This is SearchableArray1.hpp
// Changes from SearchableArray.hpp (starter):
// - Updates the included filenames for Step 1.

#ifndef SEARCHABLE_ARRAY_HPP
#define SEARCHABLE_ARRAY_HPP

#include "SafeArray1.hpp"

template <typename T>
class SearchableArray : public SafeArray<T> // all public member functions (except constructors) of SafeArray class are inherited
{
public:
  using SafeArray<T>::SafeArray; // this line tells compiler to use constructors from SafeArray
  bool search(T);                // new method just for SearchableArray
};

#include "SearchableArray1.tpp"

#endif