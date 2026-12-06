// Order.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

/**
 * IMPORTANT: define special member functions by the end.
 */

#include <string>

#include "Date.h"
#include "Item.h"
#include "Order.h"
#include "Price.h"

using namespace std;

Order::Order() {};
Order::Order(int theOrderNumber, const string &theCustomer, Date theRentOutDate,
             Date theReturnDate, Item theItem, PriceRate thePriceRate) {
  this->order_number = theOrderNumber;
  this->customer = theCustomer;
  this->rent_out_date = theRentOutDate;
  this->return_date = theReturnDate;
  this->item = theItem;
  this->price_rate = thePriceRate;
};

// Const getters (they do not change the object)
int Order::getOrderNumber() const { return order_number; };
string Order::getCustomerName() const { return customer; };
Date Order::getRentOutDate() const { return rent_out_date; };
Date Order::getReturnDate() const { return return_date; };
Item Order::getItem() const { return item; };

// special memeber functions
int Order::getDuration() const { return 0; };
Price Order::getTotalPrice() const {
  Price p;
  return p;
};
string Order::displayPriceRate() const { return "0.00/RATE"; };
