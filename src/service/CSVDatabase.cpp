// CSVDatabase.cpp

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#include "CSVDatabase.h"
#include <string>

using namespace std;

// Constructors
template <typename T> CSVDatabase<T>::CSVDatabase() : path("") {};

template <typename T>
CSVDatabase<T>::CSVDatabase(const string &thePath) : path(thePath) {};
