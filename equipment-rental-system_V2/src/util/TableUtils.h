// TableUtils.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

/**
 * Prints tables in the same style as the "dir" command in PowerShell:
 *
 *     Items: data/items.csv
 *
 * ID  Name      Custody     Daily
 * --  ----      -------     -----
 *  1  table     In stock    $2.32
 */

#ifndef TABLE_UTILS_H
#define TABLE_UTILS_H

#include <string>
#include <vector>

using namespace std;

namespace TableUtils {

void printTable(const string &title, const vector<string> &headers,
                const vector<vector<string>> &rows,
                const vector<bool> &alignRight);

// true when the file is empty, missing, or its last character is an Enter.
// Used before appending, so a new record never gets glued onto the last line
bool endsWithNewLine(const string &thePath);

}

#endif