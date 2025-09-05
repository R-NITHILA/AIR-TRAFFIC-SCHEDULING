#include <stdio.h>
#include <sqlite3.h>
#include <string.h>
#include "delay.h"

void allocate_runway_for_emergency(sqlite3 *db) {
    char query[512];
    sqlite3_stmt *stmt;
    int rc;
    char priority[35], departure[50], air[50];
    char id[6];

    // Get user input
    printf("Enter the flight ID: ");
    scanf("%5s", id); 

    printf("Domestic/International: ");
    scanf("%34s", priority); 

    printf("Enter the AirLine: ");
    scanf("%49s", air);

    printf("Enter the Departure city: ");
    scanf("%49s", departure);

    // SQL to find an available runway
    char assign_runway_sql[1000];
    sprintf(assign_runway_sql,
    "SELECT DISTINCT runway "
    "FROM flights "
    "WHERE runway NOT IN ("
    "    SELECT runway "
    "    FROM flights "
    "    WHERE ABS("
    "        (CASE "
    "            WHEN status = 'departure' THEN "
    "                (CAST(substr(departure_time, 1, 2) AS INTEGER) * 60 + CAST(substr(departure_time, 4, 2) AS INTEGER)) "
    "            WHEN status = 'arrival' THEN "
    "                (CAST(substr(arrival_time, 1, 2) AS INTEGER) * 60 + CAST(substr(arrival_time, 4, 2) AS INTEGER)) "
    "        END) - ("
    "            CAST(strftime('%%H', '01:00:00') AS INTEGER) * 60 + "
    "            CAST(strftime('%%M', '01:00:00') AS INTEGER)"
    "        )"
    "    ) < 15"
    ") "
    "ORDER BY runway ASC "
    "LIMIT 1;"
);


    sqlite3_stmt *stmt_new_runway;
    sqlite3_stmt *stmt_new_runway2;
    rc = sqlite3_prepare_v2(db, assign_runway_sql, -1, &stmt_new_runway, 0);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare runway query12: %s\n", sqlite3_errmsg(db));
        return;
    }

    int new_runway = -1;
    if (sqlite3_step(stmt_new_runway) == SQLITE_ROW)
    {
        new_runway = sqlite3_column_int(stmt_new_runway, 0);
        
    }
    
    else
    {
        printf("\nNo available runway found for emergency flight.\nSo, delaying departure flight\n");
            char select_runway[500]; 
            
            // sqlite3_finalize(stmt_new_runway);
            sprintf(select_runway,
            "SELECT DISTINCT runway,flight_id,departure_time,arrival_time FROM flights WHERE status = 'departure' AND flight_id IN ("
            " SELECT flight_id FROM flights WHERE status = 'departure' AND "
            "     ABS((CAST(substr(departure_time,1,2) AS INTEGER) * 60 + CAST(substr(departure_time,4,2) AS INTEGER)) - "
            "     (CAST(strftime('%%H', '01:00:00') AS INTEGER) * 60 + "
            "      CAST(strftime('%%M', '01:00:00') AS INTEGER))) < 15)"
            " ORDER BY runway ASC LIMIT 1;");
            //printf("Here1");
            // sqlite3_stmt *stmt_new_runway;
            rc = sqlite3_prepare_v2(db, select_runway, -1, &stmt_new_runway2, 0);
            
            const unsigned char *flight_id=NULL;
            const unsigned char *departure_time=NULL;
            const unsigned char *arrival_time=NULL;
            if (rc != SQLITE_OK)
            {
                fprintf(stderr, "Failed to prepare runway query: %s\n", sqlite3_errmsg(db));
                return;
            }
            
            if (sqlite3_step(stmt_new_runway2) == SQLITE_ROW)
            {
                new_runway = sqlite3_column_int(stmt_new_runway2, 0);
                flight_id=(const unsigned char *)sqlite3_column_text(stmt_new_runway2, 1);
                departure_time=(const unsigned char *)sqlite3_column_text(stmt_new_runway2, 2);
                arrival_time=(const unsigned char *)sqlite3_column_text(stmt_new_runway2, 3);
                printf("Fetched flight: %s\n", flight_id);
                printf("Departure time: %s\n", departure_time);
                printf("Arrival time: %s\n", arrival_time);

                //printf("Here2");
                
            }
            // printf("%s%s",departure_time,arrival_time);
            char new_dep_time[6], new_arr_time[6];  // Format HH:MM

            int dep_hours, dep_minutes, arr_hours, arr_minutes;
            sscanf(departure_time, "%d:%d", &dep_hours, &dep_minutes);
            dep_minutes += 15;
            dep_hours += dep_minutes / 60;
            dep_minutes %= 60;
            if (dep_hours>23)
                dep_hours-=24;
            sprintf(new_dep_time, "%02d:%02d", dep_hours, dep_minutes);
            sscanf(arrival_time, "%d:%d", &arr_hours, &arr_minutes);
            arr_minutes += 15;
            arr_hours += arr_minutes / 60;
            arr_minutes %= 60;
            if (arr_hours>23)
                arr_hours-=24;
            sprintf(new_arr_time, "%02d:%02d", arr_hours, arr_minutes);

  // Compute new time in minutes since midnight
  int new_dep_time_minutes = dep_hours * 60 + dep_minutes;
  int new_arr_time_minutes = arr_hours * 60 + arr_minutes;
        //printf("Here3.0");
            while (1)
        { 
            //printf("Here3");
            int is_runway_occupied=check_runway(db,flight_id, new_runway, "departure", new_dep_time_minutes, 0);
            if (!is_runway_occupied)
            {
            int final_dep_hours = new_dep_time_minutes / 60;
            int final_dep_mins = new_dep_time_minutes % 60;
            int final_arr_hours = new_arr_time_minutes / 60;
            int final_arr_mins = new_arr_time_minutes % 60;
            if (final_dep_hours>23)
                final_dep_hours-=24;
            if (final_arr_hours>23)
                final_arr_hours-=24;
            sprintf(new_dep_time, "%02d:%02d", final_dep_hours, final_dep_mins);
            sprintf(new_arr_time, "%02d:%02d", final_arr_hours, final_arr_mins);
            char update_sql[200];
            sprintf(update_sql, "UPDATE flights SET departure_time = '%s', arrival_time = '%s' WHERE flight_id = '%s';",
                new_dep_time, new_arr_time, flight_id);
            sqlite3_exec(db, update_sql, 0, 0, NULL);
           
            printf("\nNew departure time for Flight %s: %s at RUNWAY %d\n", flight_id, new_dep_time,new_runway);
            
            printf("\nThe allocated runway for emergency flight is:\t RUNWAY %d", new_runway);
            break;
            }
                
            new_dep_time_minutes+=15;
            new_arr_time_minutes+=15;
        }
         
            
        }
        
    //printf("Here4");
    // Construct the insert SQL template
    const char *insert_sql = 
        "INSERT INTO flights "
        "(flight_id, flight_date, priority, airline, departure_city, arrival_city, "
        "departure_time, arrival_time, status, duration, runway, crew_id) "
        "VALUES (?, date('now'), ?, ?, ?, 'Chennai', NULL, '01:00', 'arrival', NULL, ?, NULL);";

    sqlite3_stmt *stmt_insert;
    rc = sqlite3_prepare_v2(db, insert_sql, -1, &stmt_insert, 0);
    //printf("Here5");
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare insert statement: %s\n", sqlite3_errmsg(db));
        return;
    }

    // Bind variables to the prepared statement
    sqlite3_bind_text(stmt_insert, 1, id, -1, SQLITE_STATIC);        // flight_id
    sqlite3_bind_text(stmt_insert, 2, priority, -1, SQLITE_STATIC);   // priority
    sqlite3_bind_text(stmt_insert, 3, air, -1, SQLITE_STATIC);       // airline
    sqlite3_bind_text(stmt_insert, 4, departure, -1, SQLITE_STATIC); // departure_city
    sqlite3_bind_int(stmt_insert, 5, new_runway);                    // runway

    rc = sqlite3_step(stmt_insert);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Insert failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt_new_runway);
    sqlite3_finalize(stmt_new_runway2);
    sqlite3_finalize(stmt_insert);
}



//     // Step 1: Check for available runway
//     sprintf(query, "SELECT runway_id FROM runway WHERE status = 'AVAILABLE' LIMIT 1;");
//     rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
//     if (rc != SQLITE_OK) {
//         fprintf(stderr, "Runway Query Error: %s\n", sqlite3_errmsg(db));
//         return;
//     }

//     int runway_id = -1;
//     if (sqlite3_step(stmt) == SQLITE_ROW) {
//         runway_id = sqlite3_column_int(stmt, 0);
//     }
//     sqlite3_finalize(stmt);

//     // Step 2: If no runway available, delay a domestic flight
//     if (runway_id == -1) {
//         printf("No available runways, delaying domestic flights to allocate for emergency.\n");

//         // Find a domestic flight
//         sprintf(query, "SELECT flight_id, runway FROM flights WHERE flight_date = '%s' AND priority = 'Domestic' LIMIT 1;", date);
//         rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
//         char delayed_flight_id[32];
//         int delayed_runway_id = -1;

//         if (rc == SQLITE_OK && sqlite3_step(stmt) == SQLITE_ROW) {
//             strcpy(delayed_flight_id, (const char *)sqlite3_column_text(stmt, 0));
//             delayed_runway_id = sqlite3_column_int(stmt, 1);
//         } else {
//             printf("Error selecting domestic flight for delay.\n");
//             sqlite3_finalize(stmt);
//             return;
//         }
//         sqlite3_finalize(stmt);

//         if (delayed_runway_id != -1) {
//             // Delay the flight by 1 hour
//             sprintf(query,
//                     "UPDATE flights SET departure_time = time(departure_time, '+1 hour'), "
//                     "arrival_time = time(arrival_time, '+1 hour') WHERE flight_id = '%s' AND flight_date = '%s';",
//                     delayed_flight_id, date);
//             sqlite3_exec(db, query, NULL, NULL, NULL);

//             // Free up the runway
//             sprintf(query, "UPDATE runway SET status = 'AVAILABLE', current_flight = NULL WHERE runway_id = %d;", delayed_runway_id);
//             sqlite3_exec(db, query, NULL, NULL, NULL);

//             runway_id = delayed_runway_id;
//         }
//     }

//     // Step 3: Assign emergency flight to available/delayed runway
//     // Step 3: Assign emergency flight to available/delayed runway
// if (runway_id != -1) {
//     sprintf(query,
//             "INSERT INTO flights (flight_id, departure_city, arrival_city, departure_time, arrival_time, status, priority,airline, crew_id, runway, flight_date) "
//             "VALUES ('%s', '%s', 'Chennai', time('now'), time('now', '+1 hour'), 'EMERGENCY', '%s','%s', 'NULL', %d, '%s');",
//             flight_id, departure, priority,air, runway_id, date);

//     // printf("DEBUG: Executing INSERT query: %s\n", query);

//     char *err_msg = NULL;
//     int rc = sqlite3_exec(db, query, NULL, NULL, &err_msg);
//     if (rc != SQLITE_OK) {
//         fprintf(stderr, " ERROR inserting emergency flight: %s\n", err_msg);
//         sqlite3_free(err_msg);
//         return;
//     }

//     sprintf(query, "UPDATE runway SET status = 'OCCUPIED', current_flight = '%s' WHERE runway_id = %d;", flight_id, runway_id);
//     rc = sqlite3_exec(db, query, NULL, NULL, &err_msg);
//     if (rc != SQLITE_OK) {
//         fprintf(stderr, " ERROR updating runway status: %s\n", err_msg);
//         sqlite3_free(err_msg);
//         return;
//     }

//         printf(" Emergency landing flight %s allocated to runway %d\n", flight_id, runway_id);
//     } else {
//         printf("No runway could be allocated even after trying to delay flights.\n");
//     }

// }

void cancel_flight(sqlite3 *db, const char *flight_id, const char *date) {
    sqlite3_stmt *stmt;
    int runway_id = -1, crew_id = -1;

    const char *select_query = "SELECT runway, crew_id FROM flights WHERE flight_id = ? AND flight_date = ?;";
    if (sqlite3_prepare_v2(db, select_query, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, flight_id, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, date, -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            runway_id = sqlite3_column_int(stmt, 0);
            crew_id = sqlite3_column_int(stmt, 1);
        }
    } else {
        fprintf(stderr, "Query Error: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_finalize(stmt);

    const char *delete_query = "DELETE FROM flights WHERE flight_id = ? AND flight_date = ?;";
    if (sqlite3_prepare_v2(db, delete_query, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, flight_id, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, date, -1, SQLITE_STATIC);
        sqlite3_step(stmt);
    } else {
        fprintf(stderr, "Deletion Error: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_finalize(stmt);

    printf("Flight %s canceled for %s.\n", flight_id, date);

    if (runway_id != -1) {
        char query[128];
        sprintf(query, "UPDATE runway SET status = 'AVAILABLE', current_flight = NULL WHERE runway_id = %d;", runway_id);
        if (sqlite3_exec(db, query, NULL, NULL, NULL) != SQLITE_OK) {
            fprintf(stderr, "Runway Update Error: %s\n", sqlite3_errmsg(db));
        }
    }

    if (crew_id != -1) {
        char query[128];
        sprintf(query, "UPDATE crew SET status = 'AVAILABLE' WHERE crew_id = %d;", crew_id);
        if (sqlite3_exec(db, query, NULL, NULL, NULL) != SQLITE_OK) {
            fprintf(stderr, "Crew Update Error: %s\n", sqlite3_errmsg(db));
        }
    }
}


// void cancel_flight(sqlite3 *db, char *flight_id, const char *date) {
//     char query[256];
//     sqlite3_stmt *stmt;

//     // Corrected: Wrap flight_id in single quotes
//     sprintf(query, "SELECT runway, crew_id FROM flights WHERE flight_id = '%s' AND flight_date = '%s';", flight_id, date);
//     int rc = sqlite3_prepare_v2(db, query, -1, &stmt, NULL);
//     if (rc != SQLITE_OK) {
//         fprintf(stderr, "Query Error: %s\n", sqlite3_errmsg(db));
//         return;
//     }

//     int runway_id = -1, crew_id = -1;
//     if (sqlite3_step(stmt) == SQLITE_ROW) {
//         runway_id = sqlite3_column_int(stmt, 0);
//         crew_id = sqlite3_column_int(stmt, 1);
//     }
//     sqlite3_finalize(stmt);

//     //  Corrected: Wrap flight_id in single quotes
//     sprintf(query, "DELETE FROM flights WHERE flight_id = '%s' AND flight_date = '%s';", flight_id, date);
//     sqlite3_exec(db, query, NULL, NULL, NULL);
//     printf("Flight %s canceled for %s.\n", flight_id, date);

//     if (runway_id != -1) {
//         sprintf(query, "UPDATE runway SET status = 'AVAILABLE', current_flight = NULL WHERE runway_id = %d;", runway_id);
//         sqlite3_exec(db, query, NULL, NULL, NULL);
//     }

//     if (crew_id != -1) {
//         sprintf(query, "UPDATE crew SET status = 'AVAILABLE' WHERE crew_id = %d;", crew_id);
//         sqlite3_exec(db, query, NULL, NULL, NULL);
//     }
// }