// Price.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

/**
 * A price is kept as two whole numbers, like real money:
 * bill = dollars, cent = cents (always 0-99). 12.05 is bill 12, cent 5.
 */

#ifndef PRICE_H
#define PRICE_H

#include <iostream>
#include <string>

using namespace std;

class Price {
private:
  int bill;
  int cent;

public:
  // Constructors
  Price();
  Price(const string &theFullPrice); // "12.50", "12.5" or "12.50$"
  Price(int theBill, int theCent);   // 150 cents become 1 dollar 50 cents

  // Const getters (they do not change the object)
  string toString() const; // example: 12.05
};

#endif