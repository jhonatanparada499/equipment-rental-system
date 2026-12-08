// Item.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <string>

#include "Price.h"

using namespace std;

struct PriceDetails {
  Price per_minute;
  Price hourly;
  Price daily;
  Price weekly;
  Price monthly;
};

class Item {
private:
  int id;
  string name;
  string custody;

public:
  PriceDetails price_details;

public:
  Item();
  Item(int theId, const string &theName, const string &theCustody,
       PriceDetails thePriceDetails);

  // Const getters (they do not change the object)
  int getId() const;
  string getItemName() const;
  string getCustody() const;
  string displayPriceRate() const;
  bool isAvailable() const; // true when custody is "In stock"

  // setters
  void setCustody(const string &theCustody); // when rented or returned
};

#endif