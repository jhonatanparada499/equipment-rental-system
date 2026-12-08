// ItemCSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "ItemCSVDatabase.h"
#include "../model/Item.h" // Change later in CMakeList
#include "../util/InputUtils.h"
#include <exception>
#include <fstream>
#include <sstream>
#include <string>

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
  cout << "Constructing ItemCSVDatabase first time" << '\n';
  if (!loadRecords()) {
    cout << "loadRecords returned false" << '\n';
    status = false;
  } else {
    status = true;
  }
  cout << "status is " << status << '\n';
}
// inherited virtual funcs
//
// override keyword not allowed outside class defintion: source: compiler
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
  cout << line << '\n';
  if (line.empty()) {
    cout << "the line is empty" << '\n';
    return false;
  }

  while (getline(file, line)) {
    // add logic to skip empty lines in future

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
  cout << "displaying records" << '\n';
  if (!status) {
    cout << "Items were not loaded" << '\n';
    return;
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
    cout << item.price_details.monthly.toString();

    cout << '\n'; // line break
  }
};

// handles writing to file csv (appending)
bool ItemCSVDatabase::saveRecord(Item theItem) {
  // IMPORTANT TO USE IOS::APP to avoid deleting records by accident
  ofstream outFile(path, ios::app);
  if (!outFile.is_open()) {
    cout << "Error trying to write to file" << '\n';
    return false;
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
  //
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
//
//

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

  // lazy implementation: write everything in list_of_items to the csv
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
