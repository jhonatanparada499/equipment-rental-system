// OrderCSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "OrderCSVDatabase.h"
#include "../model/Order.h" // Change later in CMakeList
#include <vector>

/**
 * IMPORTANT: In CMakeLists.txt use target_include_directories to expose header
 * folders
 * IMPORTANT: memeber functions needs to be defined. current definitions are
 * trivial.
 */

bool OrderCSVDatabase::loadRecords() { return false; };

void OrderCSVDatabase::displayRecords() const {
  cout << "displaying order records" << '\n';
};

bool OrderCSVDatabase::saveRecord(Order theOrder) { return false; }
Order OrderCSVDatabase::createNewRecord() {
  Order newOrder;
  list_of_orders.push_back(newOrder);

  cout << "Order with no attributes created in vector..." << '\n';
  return newOrder;

  // handle item creation questions to user
};

bool OrderCSVDatabase::deleteRecord() {
  cout << "Deleting an order.." << '\n';
  return false;
};
