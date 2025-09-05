#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>

int open_database(sqlite3 **db);
void close_database(sqlite3 *db);
void display_schedule(sqlite3 *db);

#endif
