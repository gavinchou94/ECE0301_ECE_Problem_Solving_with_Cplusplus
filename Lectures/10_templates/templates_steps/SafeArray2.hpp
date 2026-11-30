// This is SafeArray2.hpp
// Changes from SafeArray1.hpp:
// - Updates the included filename to match Step 2.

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

#include "SafeArray2.tpp"

#endif