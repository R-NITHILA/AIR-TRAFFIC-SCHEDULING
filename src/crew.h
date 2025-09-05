#ifndef CREW_MODULE_H
#define CREW_MODULE_H

#include <sqlite3.h> // Needed for sqlite3 *db parameter

// Function Prototypes
void add_crew_member(sqlite3 *db);
void assign_crew_to_flight(sqlite3 *db);
void display_available_crew(sqlite3 *db);
void display_flights_with_crew(sqlite3 *db, const char *flight_id);
void display_entire_crew(sqlite3 *db);
void check_crew_assigned_flights(sqlite3 *db);
void update_duty_hours(sqlite3 *db, const char *crew_id);
void enforce_rest_periods(sqlite3 *db);

#endif // CREW_MODULE_H
