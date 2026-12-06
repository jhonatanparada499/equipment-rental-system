// ItemCSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "../model/Item.cpp" // Change later in CMakeList
#include "CSVDatabase.h"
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

class ItemCSVDatabase : public CSVDatabase {
private:
  vector<Item> list_of_items;

public:
  using CSVDatabase::CSVDatabase; // inherets constructors

  // inherited virtual funcs
  bool loadRecords() override { return false; };
  string displayRecords() override { return "displaying records..."; };

  // new funcs
  bool isAvailable(Item theItem) { return false; };
  Item &createNewItem(Item theItem) {};
};
