// OrderCSVDatabase.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#ifndef ORDERCSVDATABASE_H
#define ORDERCSVDATABASE_H

#include "../model/Order.h" // Change later in CMakeList
#include "CSVDatabase.h"
#include "ItemCSVDatabase.h"
#include <unordered_map> // for O(1)
#include <vector>

using std::string;
using std::unordered_map;
using std::vector;

class OrderCSVDatabase : public CSVDatabase<Order> {
private:
  unordered_map<int, Order> list_of_orders; // key = order number (UML)

  // orders.csv only keeps the item's ID, so this pointer is used to find the
  // item of an order, and to change its custody when it is rented or returned
  ItemCSVDatabase *itemDatabase;

  // lines of orders.csv that could not be loaded (for example, their item was
  // deleted). They are written back to the file as they are, so they are
  // never lost, and their order numbers are never used again
  vector<string> unreadable_lines;

  int biggestOrderNumber() const; // the highest order number (0 if none)
  bool rewriteFile() const;       // writes every order to the csv again

public:
  OrderCSVDatabase(const string &thePath, ItemCSVDatabase *theItemDatabase);

  // override keyword to custom implement inherited virtual function
  void displayRecords() const override;
  bool loadRecords() override;
  Order createNewRecord() override;
  bool deleteRecord() override;
  bool saveRecord(Order theRecord) override;

  // puts a rented item back in stock (asks for the item ID)
  bool returnItem();

  // dashboard: orders and money, active and past
  void displaySummary() const;
};

#endif
