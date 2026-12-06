// CSVDatabase.h

/**
 * Author(s): Jhonatan Parada & Tazim Ahmed
 * Date: December, 2026
 */

#ifndef CSVDatabase_H
#define CSVDatabase_H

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

  // to prevent memory leak
  virtual ~CSVDatabase();

  // virtual functions
  // if records succesfully loaded, then status = true;
  virtual bool loadRecords();
  virtual string displayRecords();
};

#endif
