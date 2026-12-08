// Date.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "Date.h"

#include <ctime>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

Date::Date() {
  this->year = 2000;
  this->month = 1;
  this->day = 1;
};
Date::Date(int theYear, int theMonth, int theDay) {
  this->year = theYear;
  this->month = theMonth;
  this->day = theDay;
};

// overloaded operators
bool Date::operator==(const Date &theOther) const {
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

// a date is greater when it is later
bool Date::operator>(const Date &theOther) const {
  if (this->year != theOther.year) {
    return this->year > theOther.year;
  }
  if (this->month != theOther.month) {
    return this->month > theOther.month;
  }
  return this->day > theOther.day;
}

// Const getters 
int Date::getYear() const { return year; };
int Date::getMonth() const { return month; };
int Date::getDay() const { return day; };

// setters
void Date::setYear(int theYear) { this->year = theYear; }
void Date::setMonth(int theMonth) { this->month = theMonth; }
void Date::setDay(int theDay) { this->day = theDay; }

// ---- helper functions ----

bool isLeapYear(int theYear) {
  // every 4 years, except years like 1900 (divisible by 100 but not by 400)
  return (theYear % 4 == 0 && theYear % 100 != 0) || theYear % 400 == 0;
}

int daysInMonth(int theMonth, int theYear) {
  if (theMonth == 2) {
    if (isLeapYear(theYear)) {
      return 29;
    }
    return 28;
  }
  if (theMonth == 4 || theMonth == 6 || theMonth == 9 || theMonth == 11) {
    return 30;
  }
  return 31;
}

// true if the text is only digits, like "2026" (not "20a6" or "")
bool isAllDigits(const string &theText) {
  if (theText.empty()) {
    return false;
  }
  for (char c : theText) {
    if (c < '0' || c > '9') {
      return false;
    }
  }
  return true;
}

// "2026-12-07" -> Date
Date textToDate(const string &theText) {
  // vars to read each part to
  string year_str;
  string month_str;
  string day_str;

  // cut the text at every '-'
  stringstream ss(theText);
  getline(ss, year_str, '-');
  getline(ss, month_str, '-');
  getline(ss, day_str, '-');

  if (!isAllDigits(year_str) || !isAllDigits(month_str) ||
      !isAllDigits(day_str)) {
    throw invalid_argument("Use the format YYYY-MM-DD, like 2026-12-07.");
  }

  int theYear = stoi(year_str);
  int theMonth = stoi(month_str);
  int theDay = stoi(day_str);

  if (theYear < 2000 || theYear > 2100) {
    throw invalid_argument("The year must be from 2000 to 2100.");
  }
  if (theMonth < 1 || theMonth > 12) {
    throw invalid_argument("The month must be from 1 to 12.");
  }
  if (theDay < 1 || theDay > daysInMonth(theMonth, theYear)) {
    throw invalid_argument("That day does not exist in that month.");
  }

  return Date(theYear, theMonth, theDay);
}

// Date -> "2026-12-07"
string dateToText(const Date &theDate) {
  string text = to_string(theDate.getYear()) + "-";
  if (theDate.getMonth() < 10) {
    text += "0"; // 7 -> 07
  }
  text += to_string(theDate.getMonth()) + "-";
  if (theDate.getDay() < 10) {
    text += "0";
  }
  text += to_string(theDate.getDay());
  return text;
}

// days from January 1, 2000 to the date
int daysSince2000(const Date &theDate) {
  int total = 0;

  // every full year before this one
  for (int y = 2000; y < theDate.getYear(); y++) {
    if (isLeapYear(y)) {
      total += 366;
    } else {
      total += 365;
    }
  }

  // every full month before this one
  for (int m = 1; m < theDate.getMonth(); m++) {
    total += daysInMonth(m, theDate.getYear());
  }

  // the days of this month
  total += theDate.getDay();
  return total;
}

// the computer's date today
Date today() {
  time_t now = time(nullptr);  // seconds since 1970
  tm *local = localtime(&now); // split into year, month, day...
  return Date(local->tm_year + 1900, local->tm_mon + 1, local->tm_mday);
}