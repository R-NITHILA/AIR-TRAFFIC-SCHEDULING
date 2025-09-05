#ifndef EVENT_MODULE_H
#define EVENT_MODULE_H

#include <sqlite3.h>

// Function prototypes
void allocate_runway_for_emergency(sqlite3 *db);
void cancel_flight(sqlite3 *db, char *flight_id, const char *date) ;
int check_runway(sqlite3 *db, const unsigned char *id, int runway, char *status, int new_dep_time_minutes, int new_arr_time_minutes);


#endif 
