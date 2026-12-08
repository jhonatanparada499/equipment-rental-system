// Item.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "Item.h"
#include <string>
using namespace std;

// define later if needed
Item::Item() {
  this->id = 0;
  this->name = "DNE";
  this->custody = "DNE";
  // PriceDetails defaul initilized attributes of type Price
  this->price_details = PriceDetails{};
}

Item::Item(int theId, const string &theName, const string &theCustody,
           PriceDetails thePriceDetails) {
  this->id = theId;
  this->name = theName;
  this->custody = theCustody;
  this->price_details = thePriceDetails;
};

// Const getters (they do not change the object)
int Item::getId() const { return this->id; };
string Item::getItemName() const { return this->name; };
string Item::getCustody() const { return this->custody; };
bool Item::isAvailable() const { return this->custody == "In stock"; };

// setters
void Item::setCustody(const string &theCustody) {
  this->custody = theCustody;
};