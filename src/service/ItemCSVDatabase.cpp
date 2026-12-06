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
 * folders
 */

using namespace std;

class ItemCSVDatabase : public CSVDatabase {
private:
  vector<Item> list_of_items;

public:
  using CSVDatabase::CSVDatabase; // inherets constructors

  bool loadRecords() { return false; };
  string displayRecords() { return "displaying records..."; };
};
