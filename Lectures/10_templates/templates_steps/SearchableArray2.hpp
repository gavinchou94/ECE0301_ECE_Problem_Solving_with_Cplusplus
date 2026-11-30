// This is SearchableArray2.hpp
// Changes from SearchableArray1.hpp:
// - Makes the derived class a template that inherits from SafeArray<T>.

#ifndef SEARCHABLE_ARRAY_HPP
#define SEARCHABLE_ARRAY_HPP

#include "SafeArray2.hpp"

template <typename T>
class SearchableArray : public SafeArray<T> // all public member functions (except constructors) of SafeArray class are inherited
{
public:
  using SafeArray<T>::SafeArray; // this line tells compiler to use constructors from SafeArray
  bool search(T);                // new method just for SearchableArray
};

#include "SearchableArray2.tpp"

#endif