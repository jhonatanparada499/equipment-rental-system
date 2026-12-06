// OrderCSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "../model/Order.cpp" // Change later in CMakeList
#include "CSVDatabase.h"
#include <string>
#include <vector>

/**
 * IMPORTANT: In CMakeLists.txt use target_include_directories to expose header
 * folders
 * IMPORTANT: memeber functions needs to be defined. current definitions are
 * trivial.
 */

using namespace std;

class OrderCSVDatabase : public CSVDatabase {
private:
  vector<Order> list_of_orders;

public:
  using CSVDatabase::CSVDatabase; // inherets constructors

  bool loadRecords() override { return false; };
  string displayRecords() override { return "displaying records..."; };

  // new funcs
  bool isAvailable(Order theOrder) { return false; };
  Order &createNewOrder(Order theOrder) {};
};
