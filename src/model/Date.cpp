// Date.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "Date.h"

using namespace std;

int year;
int month;
int day;

Date::Date() {};
Date::Date(int theYear, int theMonth, int theDay) {
  this->year = theYear;
  this->month = theMonth;
  this->day = theDay;
};

// overloaded operators
bool Date::operator==(const Date &theOther) {
  if (theOther.year != this->year) {
    return false;
  }
  if (theOther.month != this->month) {
    return false;
  }
  if (theOther.day != this->day) {
    return false;
  }
  return true;
}

// Const getters (they do not change the object)
int Date::getYear() const { return year; };
int Date::getMonth() const { return month; };
int Date::getDay() const { return day; };

// setters
void Date::setYear(int theYear) { this->year = theYear; }
void Date::setMonth(int theMonth) { this->month = theMonth; }
void Date::setDay(int theDay) { this->day = theDay; }
