// This is test_interface1c.cpp
// Changes from test_interface1b.cpp:
// - Demonstrates defaulted constructors, deleted copy operations, and inheritance from a class with deleted copy operations.

#define CATCH_CONFIG_MAIN

#include <cmath>
#include <iostream>
#include <type_traits>

#include "Array1.hpp"
#include "Date1c.hpp"
#include "SafeArray1.hpp"
#include "SearchableArray1.hpp"
#include "UniqueArray1.hpp"
#include "catch.hpp"

TEST_CASE("Test default construction of SafeArray", "[template]")
{
  SafeArray<int> arr;
  REQUIRE(arr.get_size() == 0);
}

TEST_CASE("Test SafeArray size construction and access using get/set", "[template]")
{
  int size = 5;
  SafeArray<int> arr(size);

  REQUIRE(arr.get_size() == size);
  for (int i = 0; i < size; i++)
  {
    arr.set(i, i);
    REQUIRE(arr.get(i) == i);
  }

  REQUIRE_THROWS_AS(arr.get(size), std::out_of_range);
  REQUIRE_THROWS_AS(arr.set(size, 0), std::out_of_range);
}

TEST_CASE("Test inheritance and search", "[template]")
{
  int size = 5;
  SearchableArray<double> arr(size);

  REQUIRE(arr.get_size() == 5);

  for (int i = 0; i < size; i++)
  {
    arr.set(i, i);            // inherited from base class
    REQUIRE(arr.get(i) == i); // inherited from base class
    REQUIRE(arr.search(i));   // derived class method
  }

  REQUIRE_FALSE(arr.search(-2));                         // derived class method
  REQUIRE_THROWS_AS(arr.set(10, 10), std::out_of_range); // inherited from base class
}

TEST_CASE("Test inheritance and redefine/override", "[template]")
{
  int size = 5;
  UniqueArray<float> uarr(size);

  REQUIRE(uarr.get_size() == 5);

  for (int i = 0; i < size; i++)
  {
    // set uarr to be [1,2,3,4,5]
    uarr.set(i, i + 1.0);                               // overridden set function
    REQUIRE(std::abs(uarr.get(i) - (i + 1.0)) <= 1e-9); // test success of overriding
  }

  // uarr.set(0, 5) would trigger exception since index 4 already holds 5
  REQUIRE_THROWS_AS(uarr.set(0, 5), std::logic_error);
  REQUIRE_NOTHROW(uarr.set(0, -2)); // -2 is not in the array yet, so this is okay
  REQUIRE(uarr.get(0) == -2);

  SafeArray<char> *sa_ptr = new UniqueArray<char>(2);
  sa_ptr->set(0, 'x');
  REQUIRE_THROWS_AS(sa_ptr->set(1, 'x'), std::logic_error);
  delete sa_ptr;
}

TEST_CASE("Test abstract class and interface inheritance", "[interface]")
{
  bool sat1 = std::is_base_of<Array<int>, SafeArray<int>>::value;
  bool sat2 = std::is_base_of<SafeArray<int>, UniqueArray<int>>::value;
  bool sat3 = std::is_base_of<SafeArray<int>, SearchableArray<int>>::value;
  bool sat4 = std::is_base_of<Array<int>, UniqueArray<int>>::value;
  bool sat5 = std::is_base_of<Array<int>, SearchableArray<int>>::value;
  REQUIRE(sat1);
  REQUIRE(sat2);
  REQUIRE(sat3);
  REQUIRE(sat4);
  REQUIRE(sat5);

  bool sat6 = std::is_abstract<Array<int>>::value;
  bool sat7 = std::is_abstract<SafeArray<int>>::value;
  REQUIRE(sat6);
  REQUIRE_FALSE(sat7);
}

TEST_CASE("Test abstract class object and pointer", "[interface]")
{
  // Array<int> arr;                   // error: an object of an abstract class
  // Array<int> *bad = new Array<int>; // error: the same, on the heap

  SafeArray<int> s(5);
  Array<int> &r = s;  // a reference to the interface
  Array<int> *p = &s; // a pointer to the interface
  p->set(0, 7);       // dynamic binding: SafeArray<int>::set
  REQUIRE(r.get(0) == 7);
  REQUIRE(p->get_size() == 5);

  UniqueArray<char> u(2);
  Array<char> *q = &u;
  q->set(0, 'x');
  REQUIRE_THROWS_AS(q->set(1, 'x'), std::logic_error); // UniqueArray<char>::set runs
}

class AnotherDerivedArray : public Array<int>
{
public:
  int get_size() const
  {
    return 0;
  }
  int get(int) const
  {
    return 0;
  }
  // Missing implementation of set(int, int),
  // which makes AnotherDerivedArray still an abstract class
};

TEST_CASE("Test derived class must implement all pure virtual functions", "[interface]")
{
  // AnotherDerivedArray arr; // uncomment to see the error

  SafeArray<double> darr; // SafeArray<double> implements all three
  REQUIRE(darr.get_size() == 0);
}

class ContinuedDerivedArray : public AnotherDerivedArray
{
public:
  void set(int index, int value) override
  {
    std::cout << "I finally finished it!" << std::endl;
  }
};

TEST_CASE("Test continued derived class implementing remaining pure virtual functions", "[interface]")
{
  ContinuedDerivedArray carr;
  carr.set(0, 42); // works: ContinuedDerivedArray has a body for every pure virtual function

  Array<int> *p = &carr; // and it is an Array<int>
  REQUIRE(p->get_size() == 0);
}

TEST_CASE("Test what default compiler constructors do", "[interface]")
{
  // After Date() = default; and original Date() constructor is commented out,
  // this still works and d1 is a Date object
  Date d1;

  // but the default constructor does not initialize the year, month, and day to valid values
  // so the following calls would read uninitialized values of d1
  // REQUIRE(d1.get_year() == Date::min_year);
  // REQUIRE(d1.get_month() == JAN);
  // REQUIRE(d1.get_day() == 1);
}

class MyClass
{
private:
  int mydata = 0;

public:
  MyClass() = default; // asked for: the compiler's default constructor
  MyClass(int n) : mydata(n)
  {
  }
  MyClass(const MyClass &) = delete;            // forbidden
  MyClass &operator=(const MyClass &) = delete; // forbidden
  ~MyClass() = default;
  int get_my_data() const
  {
    return mydata;
  }
};

class UncopyableArray
{
public:
  UncopyableArray()
  {
  }
  UncopyableArray(const UncopyableArray &) = delete;
  UncopyableArray &operator=(const UncopyableArray &) = delete;
};

class DerivedUncopyableArray : public UncopyableArray
{
private:
  int size;
  int *dataptr;

public:
  DerivedUncopyableArray() : size(0), dataptr(nullptr)
  {
  }
  int get_size()
  {
    return size;
  }
};

TEST_CASE("Test = default and = delete", "[interface]")
{
  MyClass a;    // works: MyClass() = default;
  MyClass b(5); // works
  REQUIRE(b.get_my_data() == 5);
  // MyClass c = b; // error: the copy constructor is deleted
  // a = b;         // error: copy assignment is deleted
}

TEST_CASE("Test uncopyable class and derived class from uncopyable class", "[interface]")
{
  DerivedUncopyableArray arr;
  REQUIRE(arr.get_size() == 0);

  // DerivedUncopyableArray arr2 = arr; // error
  // DerivedUncopyableArray arr3(arr);  // error

  DerivedUncopyableArray arr4;
  // arr4 = arr;                        // error
}