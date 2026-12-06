// Order.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <string>

#include "Date.h"
#include "Item.h"
#include "Price.h"

using namespace std;

enum class PriceRate { PER_MINUTE = 1, HOURLY, DAILY, WEEKLY, MONTHLY };

class Order {
private:
  int order_number;
  string customer;
  Date rent_out_date;
  Date return_date;
  Item item;
  PriceRate price_rate;

public:
  Order();
  Order(int theOrderNumber, const string &theCustomer, Date theRentOutDate,
        Date theReturnDate, Item theItem, PriceRate thePriceRate);

  // Const getters (they do not change the object)
  int getOrderNumber() const;
  string getCustomerName() const;
  Date getRentOutDate() const;
  Date getReturnDate() const;
  Item getItem() const;

  // special class functions
  int getDuration() const;
  Price getTotalPrice() const;
  string displayPriceRate() const;
};

#endif
