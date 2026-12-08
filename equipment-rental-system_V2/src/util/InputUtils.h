// InputUtils.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

#include "../model/Price.h"
#include <string>

using namespace std;

namespace InputUtils {

// Asks for a line of text (can have spaces). Keeps asking if it is empty or
// has a comma (a comma would break the csv files).
string getText(string str);

// Asks for a whole number between min and max.
int getInt(string str, int min, int max);

// overloaded function
int getInt(string str, int min);

Price getPrice(string str);

} // namespace InputUtils

#endif