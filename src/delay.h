#ifndef DELAY_H
#define DELAY_H

#include <sqlite3.h>

void flight_delay(sqlite3 *db);
int check_runway(sqlite3 *db, const unsigned char *id, int runway, char *status, int new_dep_time_minutes, int new_arr_time_minutes);
#endif