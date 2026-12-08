// menus.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

/**
 * IMPORTANT: Don't forget to delete pointers created in this file at the end
 */

#include "menus.h"

#include "../util/InputUtils.h"

#include "../service/CSVDatabase.h"
#include "../service/ItemCSVDatabase.h"
#include "../service/OrderCSVDatabase.h"

#include "../model/Item.h"
#include "../model/Order.h"

#include <stdexcept>

using namespace std;

// loading data from csv including orders and items

const string ITEMCSVPATH = "data/items.csv";
const string ORDERCSVPATH = "data/orders.csv";

// itemStore and orderStore point to the real objects. The order database
// gets itemStore so it can find items and change who has them
ItemCSVDatabase *itemStore = new ItemCSVDatabase(ITEMCSVPATH);
OrderCSVDatabase *orderStore = new OrderCSVDatabase(ORDERCSVPATH, itemStore);

// base class pointers to the same objects: calling a virtual function through
// them runs the child's version (polymorphism)
CSVDatabase<Item> *itemCSVDatabase = itemStore;
CSVDatabase<Order> *orderCSVDatabase = orderStore;

void showMainMenu() {
  cout << '\n' << "===== Equipment Rental System =====" << '\n';
  cout << "1. Dashboard" << '\n';
  cout << "2. Items" << '\n';
  cout << "3. Orders" << '\n';
  cout << "0. Exit" << '\n';
};
void mainMenu() {
  bool running = true;
  while (running) {
    showMainMenu();
    int choice = InputUtils::getInt("> ", 0, 3);
    switch (choice) {
    case 1:
      dashboardMenu();
      break;
    case 2:
      itemsMenu();
      break;
    case 3:
      ordersMenu();
      break;
    case 0:
      running = false;
      break;
    }
  }

  // delete the pointers created in this file
  delete orderStore;
  delete itemStore;
  cout << "Goodbye!" << '\n';
};

void showDashboardMenu() {
  cout << '\n' << "----- Dashboard -----" << '\n';
  cout << "1. Display summary" << '\n';
  cout << "0. Back" << '\n';
};
void dashboardMenu() {
  bool running = true;
  while (running) {
    showDashboardMenu();
    int choice = InputUtils::getInt("> ", 0, 1);
    switch (choice) {
    case 1:
      // HERE GOES SUMMARY DISPLAYMENT LOGIC
      // handled by the order CSV class
      orderStore->displaySummary();
      break;
    case 0:
      running = false;
      break;
    }
  }
};

void showItemsMenu() {
  cout << '\n' << "----- Items -----" << '\n';
  cout << "1. Display Items" << '\n';
  cout << "2. Create new item" << '\n';
  cout << "3. Delete an item" << '\n';
  cout << "0. Back" << '\n';
};
void itemsMenu() {
  bool running = true;
  while (running) {
    showItemsMenu();
    int choice = InputUtils::getInt("> ", 0, 3);
    switch (choice) {
    case 1:
      itemCSVDatabase->displayRecords();
      break;
    case 2:
      /**
       * The reason why saveItem is not called inside createNewItem is to have a
       * more modular code in case the program is developed further.
       */
      itemCSVDatabase->createNewRecord();
      break;
    case 3:
      itemCSVDatabase->deleteRecord();
      break;

    case 0:
      running = false;
      break;
    }
  }
};

void showOrdersMenu() {
  cout << '\n' << "----- Orders -----" << '\n';
  cout << "1. Display orders" << '\n';
  cout << "2. Create new order" << '\n';
  cout << "3. Delete an order" << '\n';
  cout << "4. Return an item" << '\n';
  cout << "0. Back" << '\n';
};

void ordersMenu() {
  bool running = true;
  while (running) {
    showOrdersMenu();
    int choice = InputUtils::getInt("> ", 0, 4);
    switch (choice) {
    case 1:
      orderCSVDatabase->displayRecords();
      break;
    case 2: {
      // createNewRecord throws runtime_error when the user cancels
      try {
        Order newOrder = orderCSVDatabase->createNewRecord();
        // segmentation here. saveRecord could be called inside
        // createNewRecord, but we break it down to keep the code modular
        orderCSVDatabase->saveRecord(newOrder);
      } catch (const runtime_error &e) {
        cout << e.what() << '\n';
      }
      break;
    }
    case 3:
      orderCSVDatabase->deleteRecord();
      break;
    case 4:
      orderStore->returnItem();
      break;

    case 0:
      running = false;
      break;
    }
  }
};