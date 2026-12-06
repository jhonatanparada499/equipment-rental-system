// Date.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <string>

using namespace std;

class Date {
private:
  int year;
  int month;
  int day;

public:
  Date();
  Date(int theYear, int theMonth, int theDay);

  // overloaded operators
  bool operator==(const Date &theOther);

  // Const getters (they do not change the object)
  int getYear() const;
  int getMonth() const;
  int getDay() const;

  // setters
  void setYear(int theYear);
  void setMonth(int theMonth);
  void setDay(int theDay);
};

#endif
