// This is SafeArray1.hpp
// Changes from SafeArray.hpp (starter):
// - Adds the template parameter T and uses it as the element type.
// - Includes SafeArray1.tpp for the template definitions.

#ifndef SAFE_ARRAY_HPP
#define SAFE_ARRAY_HPP

template <typename T>
class SafeArray
{
private:
  T *dataptr;
  int size;

public:
  SafeArray();
  SafeArray(int);
  virtual ~SafeArray(); // has to include this due to dataptr; virtual for deleting through a base pointer

  // this is copy constructor
  SafeArray(const SafeArray<T> &);

  // this is copy assignment
  SafeArray<T> &operator=(SafeArray<T>);

  int get_size() const;
  T get(int) const;         // change [] to get() for SafeArray object to access
  virtual void set(int, T); // change [] to set( , ) for SafeArray object to update
};

template <typename T>
SafeArray<T> operator+(const SafeArray<T> &, T); // pass by const reference

template <typename T>
SafeArray<T> operator+(T, const SafeArray<T> &); // pass by const reference

#include "SafeArray1.tpp"

#endif