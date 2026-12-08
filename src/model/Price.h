// Price.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

/**
 * IMPORTANT: cent and bill logic needs to be implemented. For example cent can
 * only be an integer between 0-99. And add operations overloading for Price +
 * Price or Price - Price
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
  Price(const string &theFullPrice);
  Price(int theBill, int theCent);

  // Const getters (they do not change the object)
  string toString() const; // example: 12.33$
};

#endif
