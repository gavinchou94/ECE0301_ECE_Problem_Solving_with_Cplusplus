// This is Date1c.cpp
// Changes from Date.cpp (starter):
// - Comments out the custom default constructor so Date1c.hpp can use Date() = default.

#include <stdexcept>

#include "Date1c.hpp"

const int Date::min_year = 1900;

// Date::Date() : year(min_year), month(JAN), day(1)
// {
// }

Date::Date(int y, MONTH m, int d) : month(m), day(d)
{
  set_year(y); // set_year() throws if the year is invalid.
}

int Date::get_year() const
{
  return year;
}

MONTH Date::get_month() const
{
  return month;
}

int Date::get_day() const
{
  return day;
}

bool Date::set_year(int y)
{
  if (y < min_year)
  {
    throw std::invalid_argument("invalid year");
  }
  year = y;
  return true;
}

bool Date::set_month(MONTH m)
{
  month = m;
  return true;
}

bool Date::set_day(int d)
{
  day = d;
  return true;
}

// custom operator == for class Date to directly compare two objects
// :: to indicate it is a member function
// can use get_year(), or directly .year
bool Date::operator==(const Date &d) const
{
  // if (year == d.get_year() && month == d.get_month() && day == d.get_day())
  if (year == d.year && month == d.month && day == d.day)
  {
    return true;
  }
  return false;
}

// custom operator < for class Date to directly compare two objects
// not having :: indicates that it is a non-member function
// should use get_year(), not .year
bool operator<(const Date &d1, const Date &d2)
{
  if (d1.get_year() < d2.get_year())
  {
    return true;
  }
  if (d1.get_year() == d2.get_year() && d1.get_month() < d2.get_month())
  {
    return true;
  }
  if (d1.get_year() == d2.get_year() && d1.get_month() == d2.get_month() && d1.get_day() < d2.get_day())
  {
    return true;
  }
  return false;
}