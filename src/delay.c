#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "delay.h"
#include "runway.h"

int check_runway(sqlite3 *db, const unsigned char *id, int runway, char *status, int new_dep_time_minutes, int new_arr_time_minutes)
{
  char check_runway_sql[400];
  sprintf(check_runway_sql,
      "SELECT COUNT(*) FROM flights "
      "WHERE flight_id != '%s' AND runway = %d AND ABS((CASE WHEN status = 'departure' THEN "
      "    (CAST(substr(departure_time,1,2) AS INTEGER)*60 + CAST(substr(departure_time,4,2) AS INTEGER)) "
      "WHEN status = 'arrival' THEN "
      "    (CAST(substr(arrival_time,1,2) AS INTEGER)*60 + CAST(substr(arrival_time,4,2) AS INTEGER)) "
      "END) - %d) < 15;",
      id, runway, status[0] == 'd' ? new_dep_time_minutes:new_arr_time_minutes);

  // For debugging, you may print the query:
  // printf("Check Query: %s\n", check_runway_sql);

  sqlite3_stmt *stmt_check;
  sqlite3_prepare_v2(db, check_runway_sql, -1, &stmt_check, 0);
  sqlite3_step(stmt_check);
  int is_runway_occupied = sqlite3_column_int(stmt_check, 0);
  sqlite3_finalize(stmt_check);
  return is_runway_occupied;
}


void flight_delay(sqlite3 *db)
{
  char id[6];
  printf("Enter the flight ID: ");
  scanf("%s", id);
  to_uppercase(id);
  int min;
  printf("Delay by how many minutes?: ");
  scanf("%d", &min);

  // Step 1: Get flight details
  sqlite3_stmt *stmt;
  char *sql = "SELECT status, departure_time, arrival_time, runway FROM flights WHERE flight_id = ?;";
  sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
  sqlite3_bind_text(stmt, 1, id, -1, SQLITE_STATIC);

  char *status, *departure_time, *arrival_time;
  int runway;
  if (sqlite3_step(stmt) == SQLITE_ROW)
  {
    status = (char *)sqlite3_column_text(stmt, 0);
    departure_time = (char *)sqlite3_column_text(stmt, 1);
    arrival_time = (char *)sqlite3_column_text(stmt, 2);
    runway = sqlite3_column_int(stmt, 3);
  }
  else
  {
      printf("Flight ID does not exist.\n");
  }
  // Step 2: Compute new time (HH:MM) and convert to minutes since midnight
  char new_dep_time[6], new_arr_time[6];  // Format HH:MM
  int dep_hours, dep_minutes, arr_hours, arr_minutes;
  sscanf(departure_time, "%d:%d", &dep_hours, &dep_minutes);
  dep_minutes += min;
  dep_hours += dep_minutes / 60;
  dep_minutes %= 60;
  if (dep_hours>23)
    dep_hours-=24;
  sprintf(new_dep_time, "%02d:%02d", dep_hours, dep_minutes);
  sscanf(arrival_time, "%d:%d", &arr_hours, &arr_minutes);
  arr_minutes += min;
  arr_hours += arr_minutes / 60;
  arr_minutes %= 60;
  if (arr_hours>23)
    arr_hours-=24;
  sprintf(new_arr_time, "%02d:%02d", arr_hours, arr_minutes);

  // Compute new time in minutes since midnight
  int new_dep_time_minutes = dep_hours * 60 + dep_minutes;
  int new_arr_time_minutes = arr_hours * 60 + arr_minutes;

  if (status[0]=='d')
    printf("\nNew departure time for Flight %s: %s\n", id, new_dep_time);
  else
    printf("New arrival time for Flight %s: %s\n", id, new_arr_time);

  // Step 3: Check runway availability
  // This query converts stored HH:MM values into minutes using substr and CAST
  
  int is_runway_occupied = check_runway(db, id, runway, status, new_dep_time_minutes, new_arr_time_minutes);
  if (!is_runway_occupied)
  {
      // Step 4: Update the flight with new time on same runway
      char update_sql[200];
      sprintf(update_sql, "UPDATE flights SET departure_time = '%s', arrival_time = '%s' WHERE flight_id = '%s';",
         new_dep_time, new_arr_time, id);
      sqlite3_exec(db, update_sql, 0, 0, NULL);
      printf("Updated successfully!\n");
      printf("\nThe allocated runway is:\t RUNWAY %d", runway);
  }
  //TILL HERE GOOD

  else
  {
    printf("Runway is occupied. Finding another...\n");
    // Step 5: Find an alternative runway using minutes conversion for each flight's time
    char find_runway_sql[400];
    sprintf(find_runway_sql,
        "SELECT DISTINCT runway FROM flights WHERE runway NOT IN"
        "(SELECT runway FROM flights WHERE ABS((CASE WHEN status = 'departure' THEN "
        "(CAST(substr(departure_time,1,2) AS INTEGER) * 60 + CAST(substr(departure_time,4,2) AS INTEGER))"
        "WHEN status = 'arrival' THEN"
        "(CAST(substr(arrival_time,1,2) AS INTEGER) * 60 + CAST(substr(arrival_time,4,2) AS INTEGER)) END) - %d) < 15) "
        "ORDER BY runway ASC LIMIT 1;",
        status[0]=='d' ? new_dep_time_minutes : new_arr_time_minutes);

    sqlite3_stmt *stmt_new_runway;
    sqlite3_prepare_v2(db, find_runway_sql, -1, &stmt_new_runway, 0);
    if (sqlite3_step(stmt_new_runway) == SQLITE_ROW)
    {
      int new_runway = sqlite3_column_int(stmt_new_runway, 0);
      sqlite3_finalize(stmt_new_runway);

      // Update to new runway
      char update_sql[200];
      sprintf(update_sql, "UPDATE flights SET departure_time = '%s', arrival_time = '%s', runway = %d WHERE flight_id = '%s';",
              new_dep_time, new_arr_time, new_runway, id);
      sqlite3_exec(db, update_sql, 0, 0, NULL);
      printf("Flight moved to Runway %d at %s\n", new_runway, status[0]=='d' ? new_dep_time : new_arr_time);
    }
    //TILL HERE GOOD

    else
    {
      printf("No runway free. Finding the nearest available slot...\n");
      new_dep_time_minutes+=15;
      new_arr_time_minutes+=15;
      int is_runway_occupied, attempts=0;
      while (1)
      {
        is_runway_occupied=check_runway(db, id, runway, status, new_dep_time_minutes, new_arr_time_minutes);
        if (!is_runway_occupied)
          break;
        new_dep_time_minutes+=15;
        new_arr_time_minutes+=15;
      }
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
         new_dep_time, new_arr_time, id);
      sqlite3_exec(db, update_sql, 0, 0, NULL);
      printf("Updated successfully!\n");
      if (status[0]=='d')
        printf("\nNew departure time for Flight %s: %s\n", id, new_dep_time);
      else
        printf("New arrival time for Flight %s: %s\n", id, new_arr_time);
      printf("\nThe allocated runway is:\t RUNWAY %d", runway);
    }
  }

  sqlite3_finalize(stmt);

}