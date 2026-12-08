// InputUtils.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "InputUtils.h"

#include <iostream>
#include <limits>
#include <string>

using namespace std;

namespace InputUtils {

// Asks for a line of text (can have spaces). Keeps asking if it is empty.
string getText(string str) {
  string text;
  while (true) {
    cout << str;
    getline(cin, text);
    if (text != "") {
      return text;
    }
    cout << "Input cannot be empty. Please try again." << endl;
  }
}

// Asks for a whole number between min and max.
int getInt(string str, int min, int max) {
  int number;
  while (true) {
    cout << str;
    cin >> number;

    if (cin.fail()) {
      cin.clear(); // reset cin
      cin.ignore(numeric_limits<streamsize>::max(),
                 '\n'); // throw away bad input
      cout << "Invalid input. Please enter a number." << endl;
    } else if (number < min || number > max) {
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Please enter a number from " << min << " to " << max << "."
           << endl;
    } else {
      // remove the leftover Enter key so getline works next time
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      return number;
    }
  }
}
int getInt(string str, int min) {
  int number;
  while (true) {
    cout << str;
    cin >> number;

    if (cin.fail()) {
      cin.clear(); // reset cin
      cin.ignore(numeric_limits<streamsize>::max(),
                 '\n'); // throw away bad input
      cout << "Invalid input. Please enter a number." << endl;
    } else if (number < min) {
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Enter a positive number" << endl;
    } else {
      // remove the leftover Enter key so getline works next time
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      return number;
    }
  }

} // namespace InputUtils
