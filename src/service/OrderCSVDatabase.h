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

class OrderCSVDatabase : public CSVDatabase<Order> {
private:
  vector<Order> list_of_orders;

public:
  using CSVDatabase::CSVDatabase;

  // override keyword to custom implement inherited virtual function
  string displayRecords() const override;
  bool loadRecords() override;
  Order createNewRecord() override;
  bool deleteRecord() override;
  bool saveRecord(Order theRecord) override;
};

#endif
