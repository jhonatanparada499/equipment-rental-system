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
}
Price getPrice(string str) {
  int bill = 0;
  int cent = 0;
  string input;

  while (true) {
    cout << str;
    cin >> input;

    // first condition: there must be a dot in string
    string::size_type dotIndex = input.find('.');
    // checks that there is only one dot in the input string

    // conditions 1) if no dot is found
    if (dotIndex == string::npos) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Invalid input. Please enter a dot to separate bill and cents."
           << endl;
      continue;
    }

    // condition 2) more than two dots in input
    if (dotIndex != input.rfind('.')) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Invalid input. Please enter one dot only." << endl;
      continue;
    }

    // at this point of program, input is something like x.x
    string::size_type begIndex = 0;
    string bill_str = input.substr(begIndex, dotIndex);

    // sanitize case user decides skip bill as in ".32"
    if (bill_str[begIndex] == '.') {
      bill_str = "0";
    }

    try {
      // condtion 3) bill_st must be a valid int
      bill = stoi(bill_str);
    } catch (const std::exception &e) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Invalid input. Please enter a valid integer as bill." << endl;
      continue;
    }

    // condition 4) check that bill is positve
    if (bill < 0) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Invalid input. Please enter a positive bill." << endl;
      continue;
    }

    // VALIDATE CENTS

    // condtion 1)
    // validate dot is not the last char in input
    if (input[dotIndex] == input.back()) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Invalid input. Please enter cents." << endl;
      continue;
    }

    // at this point the input is "[INTEGER].b"
    string cent_str = input.substr(dotIndex + 1);

    try {
      // condtion 2) cent_st must be a valid int
      cent = stoi(cent_str);
    } catch (const std::exception &e) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Invalid input. Please enter a valid integer as cent." << endl;
      continue;
    }

    // condition 3) check that cent is within 0 - 99
    if (cent < 0 || cent > 99) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Invalid input. Please enter cent from 0 to 99." << endl;
      continue;
    }

    // at this point we have something like [INTEGER].[INTEGER]
    // so we break the while loop
    break;
  }

  return Price(bill, cent);
}

} // namespace InputUtils
