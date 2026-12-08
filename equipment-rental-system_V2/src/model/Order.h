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

  // Const getters 
  int getOrderNumber() const;
  string getCustomerName() const;
  Date getRentOutDate() const;
  Date getReturnDate() const;
  Item getItem() const;
  PriceRate getPriceRate() const;

  // special class functions
  int getDuration() const;         // how many minutes/hours/days... to charge
  Price getTotalPrice() const;     // price of one unit x duration
  string displayPriceRate() const; // example: $45.00/Day
  string displayDuration() const;  // example: 3 Days
};

// helper functions 
string rateToText(PriceRate theRate);        // PriceRate::DAILY -> "DAILY"
PriceRate textToRate(const string &theText); // "DAILY" -> PriceRate::DAILY
string rateUnit(PriceRate theRate);          // PriceRate::DAILY -> "Day"

#endif