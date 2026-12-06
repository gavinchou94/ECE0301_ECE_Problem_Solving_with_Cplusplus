// This is Date1c.hpp
// Changes from Date.hpp (starter):
// - Uses Date() = default in place of the custom default constructor.

#ifndef DATE_HPP
#define DATE_HPP

enum MONTH
{
  JAN = 1,
  FEB,
  MAR,
  APR,
  MAY,
  JUN,
  JUL,
  AUG,
  SEP,
  OCT,
  NOV,
  DEC
};

class Date
{
private:
  int year;
  MONTH month;
  int day;

public:
  Date() = default;
  Date(int y, MONTH m, int d);
  int get_year() const;
  MONTH get_month() const;
  int get_day() const;
  bool set_year(int);
  bool set_month(MONTH);
  bool set_day(int);
  static const int min_year;
  bool operator==(const Date &) const; // Takes the other Date by const reference.
};

bool operator<(const Date &, const Date &); // non-member operator, or non-member function

#endif