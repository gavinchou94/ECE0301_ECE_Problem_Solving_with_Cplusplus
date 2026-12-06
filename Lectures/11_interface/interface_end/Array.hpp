#ifndef ARRAY_HPP
#define ARRAY_HPP

template <typename T>
class Array // pure virtual (interface) class
{
public:                             // don't forget the public access specifier
  virtual int get_size() const = 0; // virtual with = 0 makes it a pure virtual function
  virtual T get(int) const = 0;     // virtual with = 0 makes it a pure virtual function
  virtual void set(int, T) = 0;     // virtual with = 0 makes it a pure virtual function
  virtual ~Array() = default;       // virtual destructor is needed for proper cleanup of derived classes
};

#endif