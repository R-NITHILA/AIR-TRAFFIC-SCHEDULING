#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "runway.h"
#include "delay.h"
#include "real_events.h"

void to_uppercase(char *str)
{
  while (*str)
  {
    *str = toupper(*str);
    str++;
  }
}

void assign_runway(sqlite3 *db)
{
  printf("1. Scheduled timings\n2. Delay\n3. Emergency landing \n4. Cancel Flight \n");
  int ch;
  printf("Enter the status of flight(1/2/3/4): ");
  scanf("%d", &ch);        

  if (ch == 1)
  {
    char id[6];
    printf("Enter the flight ID: ");
    scanf("%s", id);
    to_uppercase(id);

    sqlite3_stmt *stmt;
    char *sql = "SELECT runway FROM flights WHERE flight_id = ?;";
    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    sqlite3_bind_text(stmt, 1, id, -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_ROW)
      printf("The allocated runway is:\t RUNWAY %d\n", sqlite3_column_int(stmt, 0));
    else
      printf("Flight ID does not exist.\n");
    sqlite3_finalize(stmt);
  }
  
  if (ch == 2)
  {
    flight_delay(db);
  }
  if (ch == 3)
  {
    
    allocate_runway_for_emergency(db);
  }
  if (ch == 4)
  {
    char id[6];
    printf("Enter the flight ID: ");
    scanf("%s", id); 
    char dt[20]="2025-04-28" ;
    cancel_flight(db,id,dt);
  }
}