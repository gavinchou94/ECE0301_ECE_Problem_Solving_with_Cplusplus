// This is test_templates2a.cpp
// Changes from test_templates1.cpp:
// - Tests the derived class templates.

#define CATCH_CONFIG_MAIN

#include <cmath>

#include "SafeArray2.hpp"
#include "SearchableArray2.hpp"
#include "UniqueArray2.hpp"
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