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

  // used by OrderCSVDatabase and the menus
  Item *findItem(int theId); // nullptr if there is no item with that ID
  bool updateCustody(int theId, const string &theCustody);
  int countInStock() const;   // items with custody "In stock"
  int countRentedOut() const; // items with a customer
};

#endif