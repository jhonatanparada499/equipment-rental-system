// OrderCSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "OrderCSVDatabase.h"
#include "../model/Order.h" // Change later in CMakeList
#include <string>
#include <vector>

/**
 * IMPORTANT: In CMakeLists.txt use target_include_directories to expose header
 * folders
 * IMPORTANT: memeber functions needs to be defined. current definitions are
 * trivial.
 */

bool OrderCSVDatabase::loadRecords() { return false; };

string OrderCSVDatabase::displayRecords() const {
  return "displaying order records...";
};

bool OrderCSVDatabase::saveOrder(Order theOrder) { return false; }
Order OrderCSVDatabase::createNewOrder() {
  Order newOrder;
  list_of_orders.push_back(newOrder);

  cout << "Order with no attributes created in vector..." << '\n';
  return newOrder;

  // handle item creation questions to user
};

bool OrderCSVDatabase::deleteOrder() {
  cout << "Deleting an order.." << '\n';
  return false;
};
