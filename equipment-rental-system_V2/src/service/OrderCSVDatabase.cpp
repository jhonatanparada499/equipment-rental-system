// OrderCSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "OrderCSVDatabase.h"
#include "../model/Order.h" // Change later in CMakeList
#include "../util/InputUtils.h"
#include "../util/TableUtils.h"
#include <algorithm>
#include <exception>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * IMPORTANT: In CMakeLists.txt use target_include_directories to expose header
 * folders
 *
 * orders.csv looks like this (the item column is the item's ID):
 * order_number,customer,rent_out_date,return_date,item,price_rate
 * 1,John Smith,2026-11-20,2026-11-23,1,DAILY
 */

using namespace std;

const string ORDERS_HEADER =
    "order_number,customer,rent_out_date,return_date,item,price_rate";

// the number at the start of a csv line ("7,Ana,..." -> 7), or 0 if there is
// no number
int firstNumberOf(const string &theLine) {
  try {
    return stoi(theLine.substr(0, theLine.find(',')));
  } catch (const exception &e) {
    return 0;
  }
}

// asks for a date until the user types a valid one
Date askDate(const string &thePrompt) {
  while (true) {
    string text = InputUtils::getText(thePrompt);
    try {
      return textToDate(text);
    } catch (const invalid_argument &e) {
      cout << "Invalid input. " << e.what() << '\n';
    }
  }
}

OrderCSVDatabase::OrderCSVDatabase(const string &thePath,
                                   ItemCSVDatabase *theItemDatabase)
    : CSVDatabase<Order>(thePath) {
  this->itemDatabase = theItemDatabase;
  if (!loadRecords()) {
    status = false;
  } else {
    status = true;
  }
}

int OrderCSVDatabase::biggestOrderNumber() const {
  int biggest = 0;
  for (const auto &[number, order] : list_of_orders) {
    if (number > biggest) {
      biggest = number;
    }
  }
  // numbers on lines that could not be loaded are still taken
  for (const string &line : unreadable_lines) {
    if (firstNumberOf(line) > biggest) {
      biggest = firstNumberOf(line);
    }
  }
  return biggest;
}

// lazy implementation (same idea as ItemCSVDatabase::deleteRecord): clean the
// file, write the header, then write every order again
bool OrderCSVDatabase::rewriteFile() const {
  ofstream outFile(path);
  if (!outFile.is_open()) {
    cout << "Error trying to write to file" << '\n';
    return false;
  }
  outFile << ORDERS_HEADER << '\n';

  for (int number = 1; number <= biggestOrderNumber(); number++) {
    auto it = list_of_orders.find(number);
    if (it == list_of_orders.end()) {
      continue;
    }
    const Order &order = it->second;
    outFile << order.getOrderNumber() << ",";
    outFile << order.getCustomerName() << ",";
    outFile << dateToText(order.getRentOutDate()) << ",";
    outFile << dateToText(order.getReturnDate()) << ",";
    outFile << order.getItem().getId() << ",";
    outFile << rateToText(order.getPriceRate()) << '\n';
  }

  // put back the lines that could not be loaded, exactly as they were
  for (const string &line : unreadable_lines) {
    outFile << line << '\n';
  }
  return true;
}

// loadRecords() assume a database is only loaded once in a program
bool OrderCSVDatabase::loadRecords() {
  ifstream file(path);
  if (!file) {
    cout << "CSV File not found" << '\n';
    return false;
  }

  string line;

  // skips header row
  getline(file, line);

  while (getline(file, line)) {
    // remove the '\r' that Windows editors leave at the end of a line
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    // skip empty lines
    if (line.empty()) {
      continue;
    }

    // vars to read each record to
    string number_str;
    string customer;
    string rent_out_str;
    string return_str;
    string item_str;
    string rate_str;

    // assigning values from csv fields to temp vars
    stringstream ss(line);
    getline(ss, number_str, ',');
    getline(ss, customer, ',');
    getline(ss, rent_out_str, ',');
    getline(ss, return_str, ',');
    getline(ss, item_str, ',');
    getline(ss, rate_str, ',');

    // attempting to convert every field. If one is wrong, the line is skipped
    try {
      int number = stoi(number_str);
      Date rentOut = textToDate(rent_out_str);
      Date returnDate = textToDate(return_str);
      PriceRate rate = textToRate(rate_str);

      Item *item = itemDatabase->findItem(stoi(item_str));
      if (item == nullptr) {
        throw invalid_argument("item " + item_str + " does not exist");
      }
      if (list_of_orders.count(number) == 1) {
        throw invalid_argument("order number " + number_str +
                               " is used twice");
      }

      Order order(number, customer, rentOut, returnDate, *item, rate);
      list_of_orders.insert_or_assign(number, order);
    } catch (const exception &e) {
      cerr << "Error reading line: " << line << '\n';
      cerr << e.what() << '\n';
      unreadable_lines.push_back(line); // keep it, so it is not lost
      continue;
    }
  }

  return true;
};

void OrderCSVDatabase::displayRecords() const {
  // handle status, check if csv is loaded
  if (!status) {
    cout << "Orders were not loaded" << '\n';
    return;
  }

  // unordered_map has no order, so we sort the order numbers first
  vector<int> numbers;
  for (const auto &[number, order] : list_of_orders) {
    numbers.push_back(number);
  }
  sort(numbers.begin(), numbers.end());

  // an order is Active until its return date has passed
  Date now = today();

  // TABLE VALUES: one row of texts per order
  vector<vector<string>> rows;
  for (int number : numbers) {
    const Order &order = list_of_orders.at(number);
    string orderStatus = "Active";
    if (now > order.getReturnDate()) {
      orderStatus = "Past";
    }
    rows.push_back({to_string(number), order.getItem().getItemName(),
                    order.getCustomerName(),
                    dateToText(order.getRentOutDate()),
                    dateToText(order.getReturnDate()), order.displayDuration(),
                    order.displayPriceRate(),
                    "$" + order.getTotalPrice().toString(), orderStatus});
  }

  // TABLE HEADER, then the table
  TableUtils::printTable("Orders: " + path,
                         {"ID", "Item Name", "Customer", "Rent Out", "Return",
                          "Duration", "Price Rate", "Price", "Status"},
                         rows,
                         {true, false, false, false, false, true, true, true,
                          false});
};

// handles writing to file csv (appending)
bool OrderCSVDatabase::saveRecord(Order theOrder) {
  // if the last line has no Enter at the end, the new record would be glued
  // onto it
  bool needsLineBreak = !TableUtils::endsWithNewLine(path);

  // IMPORTANT TO USE IOS::APP to avoid deleting records by accident
  ofstream outFile(path, ios::app);
  if (!outFile.is_open()) {
    cout << "Error trying to write to file" << '\n';
    return false;
  }

  if (needsLineBreak) {
    outFile << '\n';
  }

  outFile << theOrder.getOrderNumber() << ",";
  outFile << theOrder.getCustomerName() << ",";
  outFile << dateToText(theOrder.getRentOutDate()) << ",";
  outFile << dateToText(theOrder.getReturnDate()) << ",";
  outFile << theOrder.getItem().getId() << ",";
  outFile << rateToText(theOrder.getPriceRate());
  outFile << '\n'; // line break
  outFile.close();

  list_of_orders.insert_or_assign(theOrder.getOrderNumber(), theOrder);

  // the item is now with the customer
  itemDatabase->updateCustody(theOrder.getItem().getId(),
                              theOrder.getCustomerName());

  cout << "Order #" << theOrder.getOrderNumber()
       << " created successfully. Total: $"
       << theOrder.getTotalPrice().toString() << '\n';
  return true;
}

// asks the user everything a new order needs
Order OrderCSVDatabase::createNewRecord() {
  // the order number is automatic: the biggest one + 1
  int number = biggestOrderNumber() + 1;
  cout << "New order #" << number << '\n';

  string customer = InputUtils::getText("Enter customer name: ");

  Date rentOut = askDate("Enter rent out date (YYYY-MM-DD): ");
  Date returnDate = askDate("Enter return date (YYYY-MM-DD): ");
  while (rentOut > returnDate) { // uses the overloaded > operator
    cout << "Invalid input. The return date cannot be before the rent out "
            "date."
         << '\n';
    returnDate = askDate("Enter return date (YYYY-MM-DD): ");
  }

  // keep asking until the user picks an item that is in stock (0 cancels)
  Item *item = nullptr;
  while (item == nullptr) {
    int itemId = InputUtils::getInt("Enter item ID (0 to cancel): ", 0);
    if (itemId == 0) {
      // menus.cpp catches this and goes back to the orders menu
      throw runtime_error("Order cancelled.");
    }

    item = itemDatabase->findItem(itemId);
    if (item == nullptr) {
      cout << "Item with ID " << itemId << " was not found. Try again." << '\n';
    } else if (!item->isAvailable()) {
      cout << "Item with ID " << itemId << " is rented by "
           << item->getCustody() << ". Try again." << '\n';
      item = nullptr; // ask again
    }
  }

  int choice = InputUtils::getInt("Enter price rate (1. Per minute, "
                                  "2. Hourly, 3. Daily, 4. Weekly, "
                                  "5. Monthly): ",
                                  1, 5);

  // the enum values are 1 to 5, in the same order as the choices
  PriceRate rate = static_cast<PriceRate>(choice);

  Order newOrder(number, customer, rentOut, returnDate, *item, rate);
  return newOrder;
};

bool OrderCSVDatabase::deleteRecord() {
  int number = -1;
  while (true) {
    number = InputUtils::getInt("Enter ID of order to delete (0 to cancel): ",
                                0);
    if (number == 0) {
      return false;
    }
    auto it = list_of_orders.find(number);
    if (it != list_of_orders.end()) {
      break;
    }
    cout << "Order with ID " << number << " was not found. Try again." << '\n';
  }

  // if this customer still has the item, it goes back in stock
  const Order &order = list_of_orders.at(number);
  Item *item = itemDatabase->findItem(order.getItem().getId());
  if (item != nullptr && item->getCustody() == order.getCustomerName()) {
    itemDatabase->updateCustody(item->getId(), "In stock");
  }

  // erase the order from memory, then from the csv file
  list_of_orders.erase(number);
  rewriteFile();

  cout << "Order deleted successfully" << '\n';
  return true;
};

bool OrderCSVDatabase::returnItem() {
  int itemId = InputUtils::getInt("Enter ID of item being returned: ", 1);

  Item *item = itemDatabase->findItem(itemId);
  if (item == nullptr) {
    cout << "Item with ID " << itemId << " was not found." << '\n';
    return false;
  }
  if (item->isAvailable()) {
    cout << "Item with ID " << itemId << " is already in stock." << '\n';
    return false;
  }

  cout << item->getItemName() << " returned by " << item->getCustody() << "."
       << '\n';
  itemDatabase->updateCustody(itemId, "In stock");
  return true;
}

// dashboard: an order is Active until its return date has passed, then Past
void OrderCSVDatabase::displaySummary() const {
  Date now = today();
  int activeCount = 0;
  int pastCount = 0;
  int activeCents = 0;
  int pastCents = 0;

  for (const auto &[number, order] : list_of_orders) {
    // "135.00" -> 13500 cents
    string total_str = order.getTotalPrice().toString();
    string::size_type dotIndex = total_str.find('.');
    int cents = stoi(total_str.substr(0, dotIndex)) * 100 +
                stoi(total_str.substr(dotIndex + 1));

    if (now > order.getReturnDate()) {
      pastCount++;
      pastCents += cents;
    } else {
      activeCount++;
      activeCents += cents;
    }
  }

  Price activeTotal(activeCents / 100, activeCents % 100);
  Price pastTotal(pastCents / 100, pastCents % 100);
  Price allTotal((activeCents + pastCents) / 100,
                 (activeCents + pastCents) % 100);

  TableUtils::printTable(
      "Dashboard: " + dateToText(now), {"Orders", "Count", "Revenue"},
      {{"Active (rented out)", to_string(activeCount),
        "$" + activeTotal.toString()},
       {"Past (completed)", to_string(pastCount), "$" + pastTotal.toString()},
       {"Total", to_string(activeCount + pastCount),
        "$" + allTotal.toString()}},
      {false, true, true});

  int inStock = itemDatabase->countInStock();
  int rentedOut = itemDatabase->countRentedOut();
  TableUtils::printTable("Items", {"Items", "Count"},
                         {{"In stock", to_string(inStock)},
                          {"With customers", to_string(rentedOut)},
                          {"Total", to_string(inStock + rentedOut)}},
                         {false, true});
}