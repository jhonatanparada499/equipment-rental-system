// TableUtils.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "TableUtils.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace TableUtils {

// prints one row
void printRow(const vector<string> &cells, const vector<size_t> &widths,
              const vector<bool> &alignRight) {
  for (size_t col = 0; col < cells.size(); col++) {
    if (alignRight[col]) {
      cout << right;
    } else {
      cout << left;
    }
    cout << setw(widths[col]) << cells[col];

    // 3 spaces between columns
    if (col < cells.size() - 1) {
      cout << "   ";
    }
  }
  cout << left << '\n';
}

void printTable(const string &title, const vector<string> &headers,
                const vector<vector<string>> &rows,
                const vector<bool> &alignRight) {
  // title, with an empty line before and after it
  cout << '\n' << "    " << title << '\n' << '\n';

  if (rows.empty()) {
    cout << "No records found." << '\n' << '\n';
    return;
  }

  // 1) find how wide each column must be
  vector<size_t> widths;
  for (size_t col = 0; col < headers.size(); col++) {
    size_t width = headers[col].size();
    for (const vector<string> &row : rows) {
      if (row[col].size() > width) {
        width = row[col].size();
      }
    }
    widths.push_back(width);
  }

  // 2) the header names
  printRow(headers, widths, alignRight);

  // 3) the dashes under each header
  vector<string> dashes;
  for (const string &header : headers) {
    dashes.push_back(string(header.size(), '-'));
  }
  printRow(dashes, widths, alignRight);

  // 4) the rows
  for (const vector<string> &row : rows) {
    printRow(row, widths, alignRight);
  }
  cout << '\n';
}

bool endsWithNewLine(const string &thePath) {
  ifstream file(thePath);

  // missing or empty file
  if (!file || file.peek() == EOF) {
    return true;
  }

  // jump to the last character and read it
  file.seekg(-1, ios::end);
  char lastChar;
  file.get(lastChar);
  return lastChar == '\n';
}

} 