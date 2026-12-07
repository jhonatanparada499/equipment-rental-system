// ItemCSVDatabase.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#ifndef ItemCSVDatabase_H
#define ItemCSVDatabase_H

#include "../model/Item.h" // Change later in CMakeList
#include "CSVDatabase.h"
#include <vector>

using namespace std;

class ItemCSVDatabase : public CSVDatabase<Item> {
private:
  vector<Item> list_of_items;

public:
  // inherets base class constructor
  ItemCSVDatabase(const string &thePath);

  // virtual important functions
  string displayRecords() const override;
  bool loadRecords() override;
  Item createNewRecord() override;
  bool deleteRecord() override;
  bool saveRecord(Item theRecord) override;
};

#endif
