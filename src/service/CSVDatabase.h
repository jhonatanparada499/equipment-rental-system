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

class CSVDatabase {
private:
  bool status;
  string path;

public:
  // Constructors
  CSVDatabase();
  CSVDatabase(string thePath);
  //
  // // to prevent memory leak
  // virtual ~CSVDatabase();

  // virtual functions
  // if records succesfully loaded, then status = true;
  // = 0 makes the function purely virtual
  virtual bool loadRecords() = 0;
  virtual string displayRecords() = 0;
};

#endif
