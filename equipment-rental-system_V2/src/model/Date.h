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
  bool operator==(const Date &theOther) const;
  bool operator>(const Date &theOther) const; // is this date later?

  // Const getters (they do not change the object)
  int getYear() const;
  int getMonth() const;
  int getDay() const;

  // setters
  void setYear(int theYear);
  void setMonth(int theMonth);
  void setDay(int theDay);
};

// helper functions (not part of the class)
bool isLeapYear(int theYear);               // true if February has 29 days
int daysInMonth(int theMonth, int theYear); // 28, 29, 30 or 31

// "2026-12-07" -> Date. Throws invalid_argument if it is not a real date
Date textToDate(const string &theText);
string dateToText(const Date &theDate); // Date -> "2026-12-07"

// days from January 1, 2000 to the date. Subtracting two of these gives the
// number of days between two dates
int daysSince2000(const Date &theDate);

Date today(); // the computer's date today

#endif