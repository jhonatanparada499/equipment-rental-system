// Order.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

/**
 * IMPORTANT: define special member functions by the end.
 */

#include <stdexcept>
#include <string>

#include "Date.h"
#include "Item.h"
#include "Order.h"
#include "Price.h"

using namespace std;

Order::Order() {
  this->order_number = 0;
  this->customer = "DNE";
  this->price_rate = PriceRate::DAILY;
};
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
PriceRate Order::getPriceRate() const { return price_rate; };

// special memeber functions

int Order::getDuration() const {
  int days = daysSince2000(return_date) - daysSince2000(rent_out_date);

  // returned the same day
  if (rent_out_date == return_date) {
    days = 1;
  }

  switch (price_rate) {
  case PriceRate::PER_MINUTE:
    return days * 24 * 60;
  case PriceRate::HOURLY:
    return days * 24;
  case PriceRate::WEEKLY: {
    int weeks = days / 7;
    if (days % 7 != 0) {
      weeks++; // round up
    }
    return weeks;
  }
  case PriceRate::MONTHLY: {
    int months = days / 30;
    if (days % 30 != 0) {
      months++; // round up
    }
    return months;
  }
  default:
    return days; // DAILY
  }
};

// the price of one unit 
Price unitPrice(const Item &theItem, PriceRate theRate) {
  switch (theRate) {
  case PriceRate::PER_MINUTE:
    return theItem.price_details.per_minute;
  case PriceRate::HOURLY:
    return theItem.price_details.hourly;
  case PriceRate::WEEKLY:
    return theItem.price_details.weekly;
  case PriceRate::MONTHLY:
    return theItem.price_details.monthly;
  default:
    return theItem.price_details.daily;
  }
}

Price Order::getTotalPrice() const {
  Price unit = unitPrice(item, price_rate);

  // turn the price into cents so there are no decimal mistakes like amazon.com does
  string unit_str = unit.toString();
  string::size_type dotIndex = unit_str.find('.');
  int unitCents = stoi(unit_str.substr(0, dotIndex)) * 100 +
                  stoi(unit_str.substr(dotIndex + 1));

  int totalCents = unitCents * getDuration();

  // back to dollars and cents
  return Price(totalCents / 100, totalCents % 100);
};

string Order::displayPriceRate() const {
  return "$" + unitPrice(item, price_rate).toString() + "/" +
         rateUnit(price_rate);
};

string Order::displayDuration() const {
  int duration = getDuration();
  string unit = rateUnit(price_rate);
  if (duration != 1) {
    unit += "s"; // 1 Day, 2 Days
  }
  return to_string(duration) + " " + unit;
};

// ---- helper functions ----

// how a price rate is saved in orders.csv
string rateToText(PriceRate theRate) {
  switch (theRate) {
  case PriceRate::PER_MINUTE:
    return "PER_MINUTE";
  case PriceRate::HOURLY:
    return "HOURLY";
  case PriceRate::WEEKLY:
    return "WEEKLY";
  case PriceRate::MONTHLY:
    return "MONTHLY";
  default:
    return "DAILY";
  }
}

// reads a price rate back from orders.csv
PriceRate textToRate(const string &theText) {
  if (theText == "PER_MINUTE") {
    return PriceRate::PER_MINUTE;
  }
  if (theText == "HOURLY") {
    return PriceRate::HOURLY;
  }
  if (theText == "DAILY") {
    return PriceRate::DAILY;
  }
  if (theText == "WEEKLY") {
    return PriceRate::WEEKLY;
  }
  if (theText == "MONTHLY") {
    return PriceRate::MONTHLY;
  }
  throw invalid_argument("unknown price rate " + theText);
}

// the name of one unit of a price rate
string rateUnit(PriceRate theRate) {
  switch (theRate) {
  case PriceRate::PER_MINUTE:
    return "Minute";
  case PriceRate::HOURLY:
    return "Hour";
  case PriceRate::WEEKLY:
    return "Week";
  case PriceRate::MONTHLY:
    return "Month";
  default:
    return "Day";
  }
}