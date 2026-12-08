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

using namespace std;

// loading data from csv including orders and items

const string ITEMCSVPATH = "data/items.csv";
const string ORDERCSVPATH = "data/orders.csv";

CSVDatabase<Item> *itemCSVDatabase = new ItemCSVDatabase(ITEMCSVPATH);
CSVDatabase<Order> *orderCSVDatabase = new OrderCSVDatabase(ORDERCSVPATH);

void showMainMenu() {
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
};

void showDashboardMenu() {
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
      // COULD BE HANDLED BY CLASS CSV
      cout << "Displaying summary.." << '\n';
      break;
    case 0:
      running = false;
      break;
    }
  }
};

void showItemsMenu() {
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
    case 2: {
      /**
       * The reason why saveItem is not called inside createNewItem is to have a
       * more modular code in case the program is developed further.
       */
      Item newItem = itemCSVDatabase->createNewRecord();
      itemCSVDatabase->saveRecord(newItem);
      break;
    }
    case 3:

      break;

    case 0:
      running = false;
      break;
    }
  }
};

void showOrdersMenu() {
  cout << "1. Display orders" << '\n';
  cout << "2. Create new order" << '\n';
  cout << "3. Delete an order" << '\n';
  cout << "0. Back" << '\n';
};

void ordersMenu() {
  bool running = true;
  while (running) {
    showOrdersMenu();
    int choice = InputUtils::getInt("> ", 0, 3);
    switch (choice) {
    case 1:
      orderCSVDatabase->displayRecords();
      break;
    case 2: {
      Order newOrder = orderCSVDatabase->createNewRecord();
      // segmentation here. saveRecord could be called inside createNewRecord,
      // but we break it down to keep the code modular
      orderCSVDatabase->saveRecord(newOrder);
      break;
    }
    case 3:
      orderCSVDatabase->deleteRecord();
      break;

    case 0:
      running = false;
      break;
    }
  }
};
