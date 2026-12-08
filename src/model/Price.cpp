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

  this->bill = stoi(theFullPrice.substr(begIndex, dotIndex));
  this->cent = stoi(theFullPrice.substr(dotIndex + 1));
}

Price::Price(int theBill, int theCent) {
  this->bill = theBill;
  this->cent = theCent;
}

string Price::toString() const {
  string bill_str = to_string(bill); // could be zero
  string cent_str = to_string(cent); // could be zero

  return bill_str + "." + cent_str + "$";
}
