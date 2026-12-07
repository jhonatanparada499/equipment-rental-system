// ItemCSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "ItemCSVDatabase.h"
#include "../model/Item.h" // Change later in CMakeList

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

void ItemCSVDatabase::displayRecords() const {
  // handle status, check if csv is loaded
  if (!status) {
    cout << "Items were not loaded" << '\n';
  }

  // print the Records
  // TABLE HEADER
  cout << "ID" << " ";
  cout << "Name" << " ";
  cout << "Custody" << " ";
  cout << "Per Minute" << " ";
  cout << "Hourly" << " ";
  cout << "Daily" << " ";
  cout << "Weekly" << " ";
  cout << "Monthly" << '\n';
  // TABLE VALUES
  for (const auto &[id, item] : list_of_items) {
    cout << id << " ";
    cout << item.getItemName() << " ";
    cout << item.getCustody() << " ";
    cout << item.price_details.per_minute.toString() << " ";
    cout << item.price_details.hourly.toString() << " ";
    cout << item.price_details.daily.toString() << " ";
    cout << item.price_details.weekly.toString() << " ";
    cout << item.price_details.monthly.toString() << " ";
  }
};

// handles writing to file csv (appending)
bool ItemCSVDatabase::saveRecord(Item theItem) { return false; };

// this function could handle ID logic for item
Item ItemCSVDatabase::createNewRecord() {
  // propmt user for item attributes. YES, INCLUDING THE ID,
  // it makes sense becaues when entering produces, a scanner may be used
  // handle automatic id logic later

  Item newItem;
  // emplace func doesn't require pair
  list_of_items.emplace(newItem.getId(), newItem);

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
