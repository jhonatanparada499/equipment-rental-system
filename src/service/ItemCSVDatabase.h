// ItemCSVDatabase.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#ifndef ItemCSVDatabase_H
#define ItemCSVDatabase_H

#include "../model/Item.h" // Change later in CMakeList
#include "CSVDatabase.h"
#include <unordered_map> // for O(1)

// more efficient than imporitng the whole std to header files
using std::string;
using std::unordered_map;

class ItemCSVDatabase : public CSVDatabase<Item> {
private:
  unordered_map<int, Item> list_of_items;

public:
  // inherets base class constructor
  ItemCSVDatabase(const string &thePath);

  // virtual important functions
  void displayRecords() const override;
  bool loadRecords() override;
  Item createNewRecord() override;
  bool deleteRecord() override;
  bool saveRecord(Item theRecord) override;
};

#endif
