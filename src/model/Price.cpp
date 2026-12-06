// Price.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "Price.h"
#include <iostream>
#include <string>

using namespace std;

Price::Price() {
  this->bill = 0;
  this->cent = 0;
}

Price::Price(int theBill, int theCent) {
  this->bill = theBill;
  this->cent = theCent;
}

string Price::displayTotal() const {
  return to_string(bill) + "." + to_string(cent) + "$";
}
