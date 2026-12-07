// CSVDatabase.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

/**
 * This class is purely abstract because it has only virtual mem funcs
 *
 */

#ifndef CSVDATABASE_H
#define CSVDATABASE_H

#include <string>

using namespace std;

template <typename T> class CSVDatabase {
protected:
  bool status;
  string path;

public:
  // Constructors
  CSVDatabase();
  CSVDatabase(const string &thePath);
  //
  // // to prevent memory leak
  // virtual ~CSVDatabase();

  // virtual functions
  // if records succesfully loaded, then status = true;
  // = 0 makes the function purely virtual
  virtual bool loadRecords() = 0;

  // it makes sense making this virtual function const since displaying doesn't
  // change attributes
  virtual string displayRecords() const = 0;

  virtual T createNewRecord() = 0;

  virtual bool deleteRecord() = 0;
  virtual bool saveRecord(T theRecord) = 0;
};

// Constructors
template <typename T> CSVDatabase<T>::CSVDatabase() : path("") {};

template <typename T>
CSVDatabase<T>::CSVDatabase(const string &thePath) : path(thePath) {};

#endif
