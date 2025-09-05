// Crew Module - Manages crew scheduling and assignments

#include "crew.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>


// Function prototypes
void add_crew_member(sqlite3 *db);
void assign_crew_to_flight(sqlite3 *db);
void display_available_crew(sqlite3 *db);
void display_flights_with_crew(sqlite3 *db, const char *flight_id);
void display_entire_crew(sqlite3 *db);
void check_crew_assigned_flights(sqlite3 *db) ;
void update_duty_hours(sqlite3 *db, const char *crew_id);
void enforce_rest_periods(sqlite3 *db);




////****************************************************************************************************************************************** */

// Function to add a crew member
void add_crew_member(sqlite3 *db) {
    char pilot[20], att1[20], att2[20], att3[20], att4[20], att5[20];
    char id[10];

    printf("Enter crew ID: ");
    scanf("%s", id);
    printf("Enter pilot name: ");
    scanf("%s", pilot);
    printf("Enter attendant 1 name: ");
    scanf("%s", att1);
    printf("Enter attendant 2 name: ");
    scanf("%s", att2);
    printf("Enter attendant 3 name: ");
    scanf("%s", att3);
    printf("Enter attendant 4 name: ");
    scanf("%s", att4);
    printf("Enter attendant 5 name: ");
    scanf("%s", att5);

    char sql[512];
    snprintf(sql, sizeof(sql),
        "INSERT INTO crew "
        "(crew_id, pilot, attendant1, attendant2, attendant3, attendant4, attendant5, last_assigned_time, hours_worked, assigned_flight_id, duty_hours, status) "
        "VALUES ('%s', '%s', '%s', '%s', '%s', '%s', '%s', NULL, 0, NULL, 0, 'Available');",
        id, pilot, att1, att2, att3, att4, att5);
    
    

    
    char *err_msg = NULL;
    if (sqlite3_exec(db, sql, 0, 0, &err_msg) == SQLITE_OK) {
        printf("Crew member added successfully!\n");
    } else {
        fprintf(stderr, "Error adding crew member: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}


////****************************************************************************************************************************************** */

// Function to assign crew to a flight
// void assign_crew_to_flight(sqlite3 *db) {
//     char crew_id[10], flight_id[10];

//     printf("Enter Crew ID to assign: ");
//     scanf("%s", crew_id);
//     printf("Enter Flight ID to assign crew: ");
//     scanf("%s", flight_id);

//     //🔥 Check if crew exists

//     char check_crew_sql[200];
//     snprintf(check_crew_sql, sizeof(check_crew_sql),
//              "SELECT COUNT(*) FROM crew WHERE crew_id = '%s';", crew_id);

//     sqlite3_stmt *check_stmt;
//     if (sqlite3_prepare_v2(db, check_crew_sql, -1, &check_stmt, NULL) == SQLITE_OK) {
//         if (sqlite3_step(check_stmt) == SQLITE_ROW) {
//             int count = sqlite3_column_int(check_stmt, 0);
//             if (count == 0) {
//                 printf("Crew ID %s does not exist. Assignment aborted.\n", crew_id);
//                 sqlite3_finalize(check_stmt);
//                 return;
//             }
//         }
//     }
//     // Check if the crew is already assigned
//     char check_sql[256];
//     sprintf(check_sql, "SELECT assigned_flight_id FROM crew WHERE crew_id = '%s';", crew_id);

//     sqlite3_stmt *stmt;
//     if (sqlite3_prepare_v2(db, check_sql, -1, &stmt, 0) != SQLITE_OK) {
//         printf("Error checking crew availability.\n");
//         return;
//     }

//     if (sqlite3_step(stmt) == SQLITE_ROW) { 
//         const char *assigned_flight = (const char *)sqlite3_column_text(stmt, 0);
//         if (assigned_flight != NULL) { 
//             printf("Crew already assigned to Flight %s! Showing existing assignments...\n", assigned_flight);
//             sqlite3_finalize(stmt);
//             display_flights_with_crew(db, NULL); // Show all flights with assigned crew
//             return;
//         } 
//     }
//     sqlite3_finalize(stmt);

    
//     // Assign Crew to Flight
//     char assign_sql[256];
//     sprintf(assign_sql, "UPDATE flights SET crew_id = '%s' WHERE flight_id = '%s';", crew_id, flight_id);

//     if (sqlite3_exec(db, assign_sql, 0, 0, NULL) == SQLITE_OK) {
//         printf("Crew assigned to flight successfully!\n");

//         //  Update assigned_flight_id in crew table
//         char update_crew_sql[256];
//         sprintf(update_crew_sql, "UPDATE crew SET assigned_flight_id = '%s' WHERE crew_id = '%s';", flight_id, crew_id);
//         sqlite3_exec(db, update_crew_sql, 0, 0, NULL);

//         // Display flights of the assigned airline
//         display_flights_with_crew(db, NULL);
//     } else {
//         printf("Error assigning crew to flight.\n");
//     }
// }
//############################################################################################//
// void assign_crew_to_flight(sqlite3 *db) {
//     char flight_id[20], crew_id[20];
//     char *err_msg = NULL;

//     printf("Enter Flight ID: ");
//     scanf("%s", flight_id);

//     printf("Enter Crew ID to assign: ");
//     scanf("%s", crew_id);

//     char update_crew[512];
//     snprintf(update_crew, sizeof(update_crew),
//              "UPDATE crew SET status='Assigned', assigned_flight_id='%s', duty_hours = duty_hours + 1 "
//              "WHERE crew_id='%s';",
//              flight_id, crew_id);

//     int rc = sqlite3_exec(db, update_crew, 0, 0, &err_msg);
//     if (rc != SQLITE_OK) {
//         fprintf(stderr, "Crew Update Error: %s\n", err_msg);
//         sqlite3_free(err_msg);
//         return;
//     }

//     char update_flight[512];
//     snprintf(update_flight, sizeof(update_flight),
//              "UPDATE flights SET crew_id='%s' WHERE flight_id='%s';",
//              crew_id, flight_id);

//     rc = sqlite3_exec(db, update_flight, 0, 0, &err_msg);
//     if (rc != SQLITE_OK) {
//         fprintf(stderr, "Flight Update Error: %s\n", err_msg);
//         sqlite3_free(err_msg);
//         return;
//     }

//     printf("Custom assignment successful: Crew %s -> Flight %s\n", crew_id, flight_id);
// }
// void assign_crew_to_flight(sqlite3 *db) {
//     char flight_id[20], crew_id[20];
//     char *err_msg = NULL;

//     printf("Enter Flight ID: ");
//     scanf("%s", flight_id);

//     printf("Enter Crew ID to assign: ");
//     scanf("%s", crew_id);

//     // Step 1: Check if crew is available and rest period is satisfied
//     sqlite3_stmt *stmt;
//     const char *check_sql = "SELECT status, last_assigned_time FROM crew WHERE crew_id = ?;";
//     int rc = sqlite3_prepare_v2(db, check_sql, -1, &stmt, NULL);
//     if (rc != SQLITE_OK) {
//         fprintf(stderr, "Check Prep Error: %s\n", sqlite3_errmsg(db));
//         return;
//     }

//     sqlite3_bind_text(stmt, 1, crew_id, -1, SQLITE_STATIC);

//     if (sqlite3_step(stmt) == SQLITE_ROW) {
//         const char *status = (const char *)sqlite3_column_text(stmt, 0);
//         const char *last_time = (const char *)sqlite3_column_text(stmt, 1);

//         if (strcmp(status, "Assigned") == 0) {
//             printf("Crew is already assigned. Please choose another crew.\n");
//             sqlite3_finalize(stmt);
//             return;
//         }

//         // Optional: Check rest period if last_time exists
//         if (last_time) {
//             // Use SQLite's datetime functions to check if 12 hours passed
//             char rest_check_sql[256];
//             snprintf(rest_check_sql, sizeof(rest_check_sql),
//                      "SELECT (julianday('now') - julianday('%s')) * 24 AS hours_since_last FROM crew WHERE crew_id = '%s';",
//                      last_time, crew_id);

//             sqlite3_stmt *rest_stmt;
//             rc = sqlite3_prepare_v2(db, rest_check_sql, -1, &rest_stmt, NULL);
//             if (rc != SQLITE_OK) {
//                 fprintf(stderr, "Rest Check Prep Error: %s\n", sqlite3_errmsg(db));
//                 sqlite3_finalize(stmt);
//                 return;
//             }

//             if (sqlite3_step(rest_stmt) == SQLITE_ROW) {
//                 double hours = sqlite3_column_double(rest_stmt, 0);
//                 if (hours < 12.0) {
//                     printf("Crew has not completed the minimum 12-hour rest period (%.2f hours passed).\n", hours);
//                     sqlite3_finalize(rest_stmt);
//                     sqlite3_finalize(stmt);
//                     return;
//                 }
//             }
//             sqlite3_finalize(rest_stmt);
//         }
//     } else {
//         printf("Crew not found.\n");
//         sqlite3_finalize(stmt);
//         return;
//     }

//     sqlite3_finalize(stmt);

//     // Step 2: Assign crew to flight
//     char update_crew[512];
//     snprintf(update_crew, sizeof(update_crew),
//              "UPDATE crew SET status='Assigned', assigned_flight_id='%s', "
//              "duty_hours = duty_hours + 1, last_assigned_time = datetime('now') "
//              "WHERE crew_id='%s';",
//              flight_id, crew_id);

//     rc = sqlite3_exec(db, update_crew, 0, 0, &err_msg);
//     if (rc != SQLITE_OK) {
//         fprintf(stderr, "Crew Update Error: %s\n", err_msg);
//         sqlite3_free(err_msg);
//         return;
//     }

//     char update_flight[512];
//     snprintf(update_flight, sizeof(update_flight),
//              "UPDATE flights SET crew_id='%s' WHERE flight_id='%s';",
//              crew_id, flight_id);

//     rc = sqlite3_exec(db, update_flight, 0, 0, &err_msg);
//     if (rc != SQLITE_OK) {
//         fprintf(stderr, "Flight Update Error: %s\n", err_msg);
//         sqlite3_free(err_msg);
//         return;
//     }

//     printf("Custom assignment successful: Crew %s --> Flight %s\n", crew_id, flight_id);
// }
//###################################################################################################################################################//
void assign_crew_to_flight(sqlite3 *db) {
    char flight_id[20], crew_id[20];
    char *err_msg = NULL;

    printf("Enter Flight ID: ");
    scanf("%s", flight_id);

    printf("Enter Crew ID to assign: ");
    scanf("%s", crew_id);

    // Step 1: Check crew availability, duty hours, and rest
    sqlite3_stmt *stmt;
    const char *check_sql = "SELECT status, last_assigned_time, duty_hours FROM crew WHERE crew_id = ?;";
    int rc = sqlite3_prepare_v2(db, check_sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Check Prep Error: %s\n", sqlite3_errmsg(db));
        return;
    }

    sqlite3_bind_text(stmt, 1, crew_id, -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *status = (const char *)sqlite3_column_text(stmt, 0);
        const char *last_time = (const char *)sqlite3_column_text(stmt, 1);
        int duty_hours = sqlite3_column_int(stmt, 2);

        if (duty_hours >= 6) {
            printf("Crew has reached the 6-hour duty limit. Rest required.\n");
            sqlite3_finalize(stmt);
            return;
        }

        // if (strcmp(status, "Assigned") == 0) {
        //     printf("Crew is already assigned to a flight.\n");
        //     sqlite3_finalize(stmt);
        //     return;
        // }

        // Rest period enforcement: 8 hours
        if (last_time) {
            char rest_check_sql[256];
            snprintf(rest_check_sql, sizeof(rest_check_sql),
                     "SELECT (julianday('now') - julianday('%s')) * 24 AS hours_since_last FROM crew WHERE crew_id = '%s';",
                     last_time, crew_id);

            sqlite3_stmt *rest_stmt;
            rc = sqlite3_prepare_v2(db, rest_check_sql, -1, &rest_stmt, NULL);
            if (rc != SQLITE_OK) {
                fprintf(stderr, "Rest Check Prep Error: %s\n", sqlite3_errmsg(db));
                sqlite3_finalize(stmt);
                return;
            }

            if (sqlite3_step(rest_stmt) == SQLITE_ROW) {
                double hours = sqlite3_column_double(rest_stmt, 0);
                if (hours < 0.033) {
                    printf("Crew has not completed the minimum 8-hour rest period (%.2f hours passed).\n", hours);
                    sqlite3_finalize(rest_stmt);
                    sqlite3_finalize(stmt);
                    return;
                }
            }
            sqlite3_finalize(rest_stmt);
        }
    } else {
        printf("Crew not found.\n");
        sqlite3_finalize(stmt);
        return;
    }

    sqlite3_finalize(stmt);

    // Step 2: Assign crew
    char update_crew[512];
    snprintf(update_crew, sizeof(update_crew),
             "UPDATE crew SET status='Assigned', assigned_flight_id='%s', "
             "duty_hours = duty_hours + 1, last_assigned_time = datetime('now') "
             "WHERE crew_id='%s';",
             flight_id, crew_id);

    rc = sqlite3_exec(db, update_crew, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Crew Update Error: %s\n", err_msg);
        sqlite3_free(err_msg);
        return;
    }

    char update_flight[512];
    snprintf(update_flight, sizeof(update_flight),
             "UPDATE flights SET crew_id='%s' WHERE flight_id='%s';",
             crew_id, flight_id);

    rc = sqlite3_exec(db, update_flight, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Flight Update Error: %s\n", err_msg);
        sqlite3_free(err_msg);
        return;
    }

    printf("Crew %s successfully assigned to flight %s.\n", crew_id, flight_id);
}


////****************************************************************************************************************************************** */


// Function to display flights with assigned crew only
void display_flights_with_crew(sqlite3 *db, const char *flight_id)  // Corrected to use const char*
{
    char sql[256];
    
    if (flight_id) {
        // Query to fetch details for a specific flight by flight_id, but only if a crew is assigned
        sprintf(sql,
                "SELECT f.flight_id, f.departure_city, f.arrival_city, "
                "f.departure_time, f.arrival_time, f.status, "
                "f.crew_id "
                "FROM flights f WHERE f.flight_id = '%s' AND f.crew_id IS NOT NULL;",
                flight_id);
    } else {
        // Query to fetch all flights with assigned crew only
        strcpy(sql,
               "SELECT f.flight_id, f.departure_city, f.arrival_city, "
               "f.departure_time, f.arrival_time, f.status, "
               "f.crew_id "
               "FROM flights f WHERE f.crew_id IS NOT NULL;");
    }

    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Failed to fetch flight details: %s\n", sqlite3_errmsg(db));
        return;
    }

    if (flight_id) {
        printf("\n===================== Flight Details for Flight ID: %s =====================\n", flight_id);
    } else {
        printf("\n===================== Flights with Assigned Crew =====================\n");
    }

    printf("Flight | From   | To     | Dep  | Arr  | Status    | Crew ID\n");
    printf("--------------------------------------------------------------------\n");

    int found = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        printf("%-6s | %-6s | %-6s | %-5s | %-5s | %-9s | %-7s\n",
               sqlite3_column_text(stmt, 0),
               sqlite3_column_text(stmt, 1),
               sqlite3_column_text(stmt, 2),
               sqlite3_column_text(stmt, 3),
               sqlite3_column_text(stmt, 4),
               sqlite3_column_text(stmt, 5),
               sqlite3_column_text(stmt, 6));
        found = 1;
    }
    sqlite3_finalize(stmt);

    if (!found)
    {
        printf("No flights with assigned crew found.\n");
    }
}
////****************************************************************************************************************************************** */
void display_available_crew(sqlite3 *db) {
    const char *sql = "SELECT crew_id, pilot, attendant1, attendant2, attendant3, attendant4, attendant5 "
                      "FROM crew WHERE status = 'Available';";

    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch available crew: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\n==================================== Available Crew ============================\n");
    printf("Crew ID | Pilot   | Attendant1 | Attendant2 | Attendant3 | Attendant4 | Attendant5\n");
    printf("----------------------------------------------------------------------------------\n");

    int found = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("%-8s | %-7s | %-10s | %-10s | %-10s | %-10s | %-10s\n",
               sqlite3_column_text(stmt, 0),
               sqlite3_column_text(stmt, 1),
               sqlite3_column_text(stmt, 2),
               sqlite3_column_text(stmt, 3),
               sqlite3_column_text(stmt, 4),
               sqlite3_column_text(stmt, 5),
               sqlite3_column_text(stmt, 6));
        found = 1;
    }
    sqlite3_finalize(stmt);

    if (!found) {
        printf("No available crew found.\n");
    }
}

////****************************************************************************************************************************************** */

void display_entire_crew(sqlite3 *db)
{
    char sql[512];
    
    // Query to fetch flight details and crew details only for flights that have a crew assigned
    strcpy(sql,
           "SELECT f.flight_id, f.departure_city, f.arrival_city, f.departure_time, "
           "f.arrival_time, f.status, "
           "c.pilot, c.attendant1, c.attendant2, c.attendant3, c.attendant4, c.attendant5 "
           "FROM flights f "
           "JOIN crew c ON f.crew_id = c.crew_id;");  // Only join flights with assigned crew
    
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    if (rc != SQLITE_OK)
    {
        fprintf(stderr, " Failed to fetch flight details: %s\n", sqlite3_errmsg(db));
        return;
    }

    printf("\n=============================================== Flights with Assigned Crew =====================================================\n");
    printf("Flight ID | From   | To     | Dep  | Arr  | Status    | Pilot     | Attendant1 | Attendant2 | Attendant3 | Attendant4 | Attendant5\n");
    printf("----------------------------------------------------------------------------------------------------------------------------------\n");

    int found = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        printf("%-10s | %-6s | %-6s | %-5s | %-5s | %-9s | %-9s | %-10s | %-10s | %-10s | %-10s | %-10s\n",
               sqlite3_column_text(stmt, 0),
               sqlite3_column_text(stmt, 1),
               sqlite3_column_text(stmt, 2),
               sqlite3_column_text(stmt, 3),
               sqlite3_column_text(stmt, 4),
               sqlite3_column_text(stmt, 5),
               sqlite3_column_text(stmt, 6),  // Pilot
               sqlite3_column_text(stmt, 7),  // Attendant1
               sqlite3_column_text(stmt, 8),  // Attendant2
               sqlite3_column_text(stmt, 9),  // Attendant3
               sqlite3_column_text(stmt, 10), // Attendant4
               sqlite3_column_text(stmt, 11)); // Attendant5
        found = 1;
    }
    sqlite3_finalize(stmt);

    if (!found)
    {
        printf("No flights with assigned crew found.\n");
    }
}
////****************************************************************************************************************************************** */
// Function to check the flights assigned to a specific crew member
void check_crew_assigned_flights(sqlite3 *db) {
    char crew_id[10];
    
    // Get the crew ID from the user
    printf("Enter Crew ID to check assigned flights: ");
    scanf("%s", crew_id);

    char sql[512];
    // Query to find all flights that are assigned to the given crew member
    sprintf(sql,
            "SELECT f.flight_id, f.departure_city, f.arrival_city, f.departure_time, "
            "f.arrival_time, f.status "
            "FROM flights f "
            "WHERE f.crew_id = '%s';", crew_id);

    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch assigned flight details: %s\n", sqlite3_errmsg(db));
        return;
    }

    // Print the results header
    printf("\n===================== Assigned Flights for Crew ID: %s =====================\n", crew_id);
    printf("Flight ID | From   | To     | Dep  | Arr  | Status    \n");
    printf("--------------------------------------------------------\n");

    int found = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("%-10s | %-6s | %-6s | %-5s | %-5s | %-9s\n",
               sqlite3_column_text(stmt, 0),   // Flight ID
               sqlite3_column_text(stmt, 1),   // Departure city
               sqlite3_column_text(stmt, 2),   // Arrival city
               sqlite3_column_text(stmt, 3),   // Departure time
               sqlite3_column_text(stmt, 4),   // Arrival time
               sqlite3_column_text(stmt, 5));  // Status
        found = 1;
    }
    sqlite3_finalize(stmt);

    if (!found) {
        printf("No flights assigned to Crew ID: %s.\n", crew_id);
    }
}
    // Function to update duty hours of a crew member
void update_duty_hours(sqlite3 *db, const char *crew_id) 
{
    char *err_msg = 0;
    char sql[512];

    // Increase duty hours by 2 (assuming a 2-hour flight duration)
    snprintf(sql, sizeof(sql),
             "UPDATE crew SET duty_hours = duty_hours + 2, "
             "last_assigned_time = datetime('now') "
             "WHERE crew_id = '%s';", crew_id);

    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error in update_duty_hours: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Duty hours updated successfully for crew %s.\n", crew_id);
    }
}

void enforce_rest_periods(sqlite3 *db) {
    sqlite3_stmt *stmt;
    const char *sql = "SELECT crew_id, pilot, last_assigned_time FROM crew WHERE last_assigned_time IS NOT NULL;";
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    
    if (rc != SQLITE_OK) {
        printf("Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *crew_id = (const char *)sqlite3_column_text(stmt, 0);
        const char *pilot = (const char *)sqlite3_column_text(stmt, 1);
        const char *last_assigned_time = (const char *)sqlite3_column_text(stmt, 2);

        sqlite3_stmt *rest_stmt;
        const char *rest_sql = "SELECT CAST((julianday('now') - julianday(?)) * 24 AS INTEGER);";
        rc = sqlite3_prepare_v2(db, rest_sql, -1, &rest_stmt, NULL);
        if (rc != SQLITE_OK) {
            printf("Failed to prepare rest statement: %s\n", sqlite3_errmsg(db));
            continue;
        }

        sqlite3_bind_text(rest_stmt, 1, last_assigned_time, -1, SQLITE_STATIC);

        if (sqlite3_step(rest_stmt) == SQLITE_ROW) {
            int hours_since_rest = sqlite3_column_int(rest_stmt, 0);
            if (hours_since_rest < 360) {
                printf(" Crew members of ID: %s has not had enough rest. Marking unavailable.\n", crew_id);

                char update_sql[256];
                snprintf(update_sql, sizeof(update_sql),
                         "UPDATE crew SET status = 'Unavailable' WHERE crew_id = '%s';",
                         crew_id);
                char *err_msg = NULL;
                sqlite3_exec(db, update_sql, 0, 0, &err_msg);
                if (err_msg) {
                    printf("Update error: %s\n", err_msg);
                    sqlite3_free(err_msg);
                }
            }
        }
        sqlite3_finalize(rest_stmt);
    }

    sqlite3_finalize(stmt);
    printf("Rest period enforcement completed.\n");
}
