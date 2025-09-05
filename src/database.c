#include <stdio.h>
#include "database.h"

int open_database(sqlite3 **db) {
    int rc = sqlite3_open("air_traffic.db", db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(*db));
        return 1;
    }
    return 0;
}

void close_database(sqlite3 *db) {
    sqlite3_close(db);
}

void display_schedule(sqlite3 *db)
{
    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM flights;";
    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    printf("%-10s %-15s %-20s %-25s %-15s %-15s %-15s %-15s %-10s %-10s %-10s %-10s\n",
        "FLIGHT_ID", "DATE", "PRIORITY", "AIRLINE",  "FROM", "TO", "DEPARTURE", "ARRIVAL", "STATUS", "DURATION", "RUNWAY", "CREW_ID");

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        printf("%-10s %-15s %-20s %-25s %-15s %-15s %-15s %-15s %-10s %-10d %-10d %-10s\n",
            sqlite3_column_text(stmt, 0),  // flight_id
            sqlite3_column_text(stmt, 1),  // flight_date
            sqlite3_column_text(stmt, 3),  // airline
            sqlite3_column_text(stmt, 2),  // priority
            sqlite3_column_text(stmt, 4),  // departure_city
            sqlite3_column_text(stmt, 5),  // arrival_city
            sqlite3_column_text(stmt, 6),  // departure_time
            sqlite3_column_text(stmt, 7),  // arrival_time
            sqlite3_column_text(stmt, 8),  // status
            sqlite3_column_int(stmt, 9),   // duration
            sqlite3_column_int(stmt, 10),  // runway
            sqlite3_column_text(stmt, 11)  // crew_id
        );
    }

    sqlite3_finalize(stmt);
}
