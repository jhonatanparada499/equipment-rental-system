// ItemCSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "ItemCSVDatabase.h"
#include "../model/Item.h" // Change later in CMakeList
#include "../util/InputUtils.h"
#include "../util/TableUtils.h"
#include <algorithm>
#include <exception>
#include <fstream>
#include <sstream>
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
  } else {
    status = true;
  }
}
// inherited virtual funcs
// loadRecords() assume a database is only loaded once in a program
bool ItemCSVDatabase::loadRecords() {
  ifstream file(path);
  if (!file) {
    cout << "CSV File not found" << '\n';
    return false;
  }

  string line;

  // skips header row
  getline(file, line);
  // returns false if csv file is empty
  if (line.empty()) {
    return false;
  }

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
    int id = 0;
    string string_id;
    string name;
    string custody;

    PriceDetails priceDetails;
    string price_per_minute;
    string price_hourly;
    string price_daily;
    string price_weekly;
    string price_monthly;

    // assigning values from csv fields to temp vars
    stringstream ss(line);
    getline(ss, string_id, ',');
    getline(ss, name, ',');
    getline(ss, custody, ',');
    getline(ss, price_per_minute, ',');
    getline(ss, price_hourly, ',');
    getline(ss, price_daily, ',');
    getline(ss, price_weekly, ',');
    getline(ss, price_monthly, ',');

    // attempting to convert id and creating Price objects
    try {
      id = stoi(string_id);
      priceDetails = {Price(price_per_minute), Price(price_hourly),
                      Price(price_daily), Price(price_weekly),
                      Price(price_monthly)};
    } catch (const exception &e) {
      cerr << "Error reading line: " << line << '\n';
      cerr << e.what() << '\n';
      continue;
    }

    // Create Item objecst and insert or assign into list_of_items
    Item item(id, name, custody, priceDetails);

    // move is used to avoid overhead in copying item object again
    // Don't attempt to access item or modify item after this move operation
    list_of_items.insert_or_assign(id, std::move(item));
  }

  return true;
};

void ItemCSVDatabase::displayRecords() const {
  // handle status, check if csv is loaded
  if (!status) {
    cout << "Items were not loaded" << '\n';
    return;
  }

  // unordered_map has no order, so we sort the IDs first
  vector<int> ids;
  for (const auto &[id, item] : list_of_items) {
    ids.push_back(id);
  }
  sort(ids.begin(), ids.end());

  // TABLE VALUES: one row of texts per item
  vector<vector<string>> rows;
  for (int id : ids) {
    const Item &item = list_of_items.at(id);
    rows.push_back({to_string(id), item.getItemName(), item.getCustody(),
                    "$" + item.price_details.per_minute.toString(),
                    "$" + item.price_details.hourly.toString(),
                    "$" + item.price_details.daily.toString(),
                    "$" + item.price_details.weekly.toString(),
                    "$" + item.price_details.monthly.toString()});
  }

  // TABLE HEADER, then the table (numbers and prices are right aligned)
  TableUtils::printTable(
      "Items: " + path,
      {"ID", "Name", "Custody", "Per Minute", "Hourly", "Daily", "Weekly",
       "Monthly"},
      rows, {true, false, false, true, true, true, true, true});
};

// handles writing to file csv (appending)
bool ItemCSVDatabase::saveRecord(Item theItem) {
  // if the last line of the file has no Enter at the end (someone edited the
  // file by hand), the new record would be glued onto that line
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

  outFile << theItem.getId() << ",";
  outFile << theItem.getItemName() << ",";
  outFile << theItem.getCustody() << ",";
  outFile << theItem.price_details.per_minute.toString() << ",";
  outFile << theItem.price_details.hourly.toString() << ",";
  outFile << theItem.price_details.daily.toString() << ",";
  outFile << theItem.price_details.weekly.toString() << ",";
  outFile << theItem.price_details.monthly.toString();
  outFile << '\n'; // line break

  return true;
};

// this function could handle ID logic for item
Item ItemCSVDatabase::createNewRecord() {
  // propmt user for item attributes. YES, INCLUDING THE ID,
  // it makes sense becaues when entering produces, a scanner may be used
  // handle automatic id logic later

  int id = 0;
  string name;
  string custody;
  PriceDetails priceDetails;

  id = InputUtils::getInt("Enter ID: ", 0);
  name = InputUtils::getText("Enter name: ");
  custody = InputUtils::getText("Enter custody: ");
  priceDetails = {InputUtils::getPrice("Enter Price per minute: "),
                  InputUtils::getPrice("Enter price Hourly: "),
                  InputUtils::getPrice("Enter price daily: "),
                  InputUtils::getPrice("Enter price weekly: "),
                  InputUtils::getPrice("Enter price monthly: ")

  };

  Item newItem(id, name, custody, priceDetails);

  // maybe call the saveRecord function here to write to csv file
  // saveRecord(newItem);
  saveRecord(newItem);

  list_of_items.insert_or_assign(id, std::move(newItem));
  cout << "Item created successfully" << '\n';

  // return the Item objec
  return list_of_items.find(id)->second;
  // handle item creation questions to user
};

// creating handles the info passed by user, the inherited "addRecord"
// function should put the new Item in memory created by createNewItem and
// passed to the addNewRecord function

/**
 * 1) Asks user for item ID
 * 2) Removes Item from list_of_items and from csv file
 */
bool ItemCSVDatabase::deleteRecord() {
  int id = -1;
  while (true) {
    id = InputUtils::getInt("Enter Id of item to delete: ", 0);
    auto it = list_of_items.find(id);
    if (it != list_of_items.end()) {
      break;
    }
    cout << "Item with ID " << id << " was not found. Try again." << '\n';
  }

  // erase the item from memory
  list_of_items.erase(id);

  // write everything in list_of_items to the csv
  // remove from the csv file
  // clean file and add header
  ofstream outFile(path);
  outFile << "id" << ",";
  outFile << "name" << ",";
  outFile << "custody" << ",";
  outFile << "price_per_minute" << ",";
  outFile << "price_hourly" << ",";
  outFile << "price_daily" << ",";
  outFile << "price_weekly" << ",";
  outFile << "price_monthly" << '\n';

  outFile.close(); // importnat because saveRecord uses this file

  // call saveRecord on the unordered_map to reflect active items
  for (const auto &[id, item] : list_of_items) {
    saveRecord(item);
  }

  cout << "Item deleted successfully" << '\n';
  return true;
};
// validate that id exists in list_of_items

// returns the address of the item in the map, or nullptr when the ID does not
// exist. Used by OrderCSVDatabase to find the item of an order
Item *ItemCSVDatabase::findItem(int theId) {
  auto it = list_of_items.find(theId);
  if (it == list_of_items.end()) {
    return nullptr;
  }
  return &it->second;
}

// changes who has the item (a customer's name or "In stock") and saves it
bool ItemCSVDatabase::updateCustody(int theId, const string &theCustody) {
  Item *item = findItem(theId);
  if (item == nullptr) {
    return false;
  }
  item->setCustody(theCustody);

  // same implementation as deleteRecord
  // item in list_of_items again
  ofstream outFile(path);
  outFile << "id,name,custody,price_per_minute,price_hourly,price_daily,"
             "price_weekly,price_monthly"
          << '\n';
  outFile.close(); // important because saveRecord uses this file

  for (const auto &[id, item] : list_of_items) {
    saveRecord(item);
  }
  return true;
}

// how many items are in the shop, and how many are with customers
int ItemCSVDatabase::countInStock() const {
  int count = 0;
  for (const auto &[id, item] : list_of_items) {
    if (item.isAvailable()) {
      count++;
    }
  }
  return count;
}
int ItemCSVDatabase::countRentedOut() const {
  return list_of_items.size() - countInStock();
}