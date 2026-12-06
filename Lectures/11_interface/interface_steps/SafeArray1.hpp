// This is SafeArray1.hpp
// Changes from SafeArray.hpp (starter):
// - Includes Array1.hpp and derives SafeArray<T> from Array<T>.

#ifndef SAFE_ARRAY_HPP
#define SAFE_ARRAY_HPP

#include "Array1.hpp"

template <typename T>
class SafeArray : public Array<T> // derive SafeArray from Array<T>
{
private:
  T *dataptr;
  int size;

public:
  SafeArray();
  SafeArray(int);
  virtual ~SafeArray(); // has to include this due to dataptr; virtual for deleting through a base pointer

  // Copy constructor.
  SafeArray(const SafeArray<T> &);

  // Copy assignment.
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