// Price.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "Price.h"
#include <string>

using namespace std;

Price::Price() {
  this->bill = 0;
  this->cent = 0;
}

// constructor used to build Price object from string such as 1.23 or 4.00
Price::Price(const string &theFullPrice) {
  // temp vars to extract bill
  string::size_type dotIndex = theFullPrice.find('.');
  string::size_type begIndex = 0;

  // no dot, as in "12": 12 dollars and 0 cents
  if (dotIndex == string::npos) {
    this->bill = stoi(theFullPrice);
    this->cent = 0;
    return;
  }

  string cent_str = theFullPrice.substr(dotIndex + 1);
  // one digit, as in "12.5": that means 50 cents, not 5 cents
  if (cent_str.size() == 1) {
    cent_str += "0";
  }

  this->bill = stoi(theFullPrice.substr(begIndex, dotIndex));
  this->cent = stoi(cent_str);
}

Price::Price(int theBill, int theCent) {
  this->bill = theBill;
  this->cent = theCent;
}

string Price::toString() const {
  string bill_str = to_string(bill); // could be zero
  string cent_str = to_string(cent); // could be zero

  // 5 cents must be "05", otherwise 14.05 would show as 14.5
  if (cent < 10) {
    cent_str = "0" + cent_str;
  }

  return bill_str + "." + cent_str;
}