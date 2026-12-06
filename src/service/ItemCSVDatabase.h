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

class ItemCSVDatabase : public CSVDatabase {
private:
  vector<Item> list_of_items;

public:
  using CSVDatabase::CSVDatabase;

  string displayRecords() override;
  bool loadRecords() override;

  bool isAvailable(Item theItem);
  bool saveItem(Item theItem);
  Item createNewItem();
  bool deleteItem();
};

#endif
