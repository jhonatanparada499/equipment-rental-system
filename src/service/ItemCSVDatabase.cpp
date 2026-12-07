// ItemCSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "ItemCSVDatabase.h"
#include "../model/Item.h" // Change later in CMakeList
#include <string>
#include <vector>

/**
 * IMPORTANT: In CMakeLists.txt use target_include_directories to expose header
 * folders.
 *
 * IMPORTANT: memeber functions needs to be defined. current definitions are
 * trivial.
 *
 */

using namespace std;

ItemCSVDatabase::ItemCSVDatabase(const string &thePath)
    : CSVDatabase<Item>(thePath) {
  if (!loadRecords()) {
    status = false;
  }
}
// inherited virtual funcs
//
// override keyword not allowed outside class defintion: source: compiler
bool ItemCSVDatabase::loadRecords() { return false; };

string ItemCSVDatabase::displayRecords() const {
  return "displaying item records...";
};

// handles writing to file csv (appending)
bool ItemCSVDatabase::saveRecord(Item theItem) { return false; };

// this function could handle ID logic for item
Item ItemCSVDatabase::createNewRecord() {
  Item newItem;
  list_of_items.push_back(newItem);

  cout << "Item with no attributes created in vector..." << '\n';
  return newItem;

  // handle item creation questions to user
}; // creating handles the info passed by user, the inherited "addRecord"
// function should put the new Item in memory created by createNewItem and
// passed to the addNewRecord function
//
//

/**
 * 1) Asks user for item ID
 * 2) Removes Item from list_of_items and from csv file
 */
bool ItemCSVDatabase::deleteRecord() { return false; };

;
