// OrderCSVDatabase.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#ifndef ORDERCSVDATABASE_H
#define ORDERCSVDATABASE_H

#include "../model/Order.h" // Change later in CMakeList
#include "CSVDatabase.h"
#include <vector>

using namespace std;

class OrderCSVDatabase : public CSVDatabase {
private:
  vector<Order> list_of_orders;

public:
  using CSVDatabase::CSVDatabase;

  // override keyword to custom implement inherited virtual function
  string displayRecords() override;
  bool loadRecords() override;

  bool isAvailable(Order theOrder);
  bool saveOrder(Order theOrder);
  Order createNewOrder();
  bool deleteOrder();
};

#endif
