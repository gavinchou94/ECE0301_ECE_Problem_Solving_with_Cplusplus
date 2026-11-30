// This is UniqueArray2.hpp
// Changes from UniqueArray1.hpp:
// - Makes the derived class a template that inherits from SafeArray<T>.

#ifndef UNIQUE_ARRAY_HPP
#define UNIQUE_ARRAY_HPP

#include "SafeArray2.hpp"

template <typename T>
class UniqueArray : public SafeArray<T> // all public member functions (except constructors) of SafeArray class are inherited
{
public:
  using SafeArray<T>::SafeArray;
  // above line also tells how to construct a derived class, same as using the following constructors
  // UniqueArray();
  // UniqueArray(int);
  // UniqueArray(const UniqueArray &);

  void set(int, T) override final; // derived class function overriding base class function
                                   // If "virtual" is not added to SafeArray base class, "override" makes this a compile error
                                   // If "virtual" is added to SafeArray base class, this overrides base class function
};

#include "UniqueArray2.tpp"

#endif