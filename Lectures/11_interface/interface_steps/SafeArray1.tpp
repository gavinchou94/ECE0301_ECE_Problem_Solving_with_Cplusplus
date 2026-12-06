// This is SafeArray1.tpp
// Changes from SafeArray.tpp (starter):
// - Updates the included filenames for Step 1.

#include <algorithm>
#include <stdexcept>

#include "SafeArray1.hpp"

template <typename T>
SafeArray<T>::SafeArray() : dataptr(nullptr), size(0)
{
}

template <typename T>
SafeArray<T>::SafeArray(int s) : size(s)
{
  dataptr = new T[size];
  for (int i = 0; i < size; i++)
  {
    dataptr[i] = T();
  }
}

template <typename T>
SafeArray<T>::~SafeArray()
{
  delete[] dataptr;
}

template <typename T>
SafeArray<T>::SafeArray(const SafeArray<T> &s)
{
  size = s.size;
  dataptr = new T[size];
  for (int i = 0; i < size; i++)
  {
    dataptr[i] = s.dataptr[i];
  }
}

template <typename T>
SafeArray<T> &SafeArray<T>::operator=(SafeArray<T> s)
{
  size = s.size;
  std::swap(dataptr, s.dataptr); // this requires <algorithm>
  return *this;
  // Copy-swap idiom: pass by value, swap with the copy, and return *this.
}

template <typename T>
int SafeArray<T>::get_size() const
{
  return size;
}

// int SafeArray::operator[](int idx) const
// {
//     if (idx<0 || idx>=size){
//         throw std::out_of_range("Index out of range");
//     }
//     return dataptr[idx];
// }

template <typename T>
T SafeArray<T>::get(int idx) const // accessing, similar to operator[], avoid derived class overloading operators
{
  if (idx < 0 || idx >= size)
  {
    throw std::out_of_range("Index out of range");
  }
  return dataptr[idx];
}

// int & SafeArray::operator[](int idx)
// {
//     if (idx<0 || idx>=size){
//         throw std::out_of_range("Index out of range");
//     }
//     return dataptr[idx];
// }

template <typename T>
void SafeArray<T>::set(int idx, T val) // updating, similar to operator[], avoid derived class overloading operators
{
  if (idx < 0 || idx >= size)
  {
    throw std::out_of_range("Index out of range");
  }
  dataptr[idx] = val;
}

// Implement a non-member operator overload.
template <typename T>
SafeArray<T> operator+(const SafeArray<T> &a, T b)
{
  SafeArray<T> result(a.get_size()); // element-wise adding b
  for (int i = 0; i < result.get_size(); i++)
  {
    result.set(i, a.get(i) + b);
  }
  return result;
}

template <typename T>
SafeArray<T> operator+(T a, const SafeArray<T> &b)
{
  return operator+(b, a);
}