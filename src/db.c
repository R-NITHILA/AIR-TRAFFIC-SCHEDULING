#include <stdio.h>
#include <sqlite3.h>
int main()
{
  sqlite3 *db;
  char *err_msg=NULL;
  int rc;
  rc=sqlite3_open("air_traffic.db",&db);
  if (rc)
  {
    fprintf(stderr, "Cant open database: %s\n", sqlite3_errmsg(db));
    return 1;
  }
  else
    printf("Opened database successfully\n");
    const char *create_flight_template = "CREATE TABLE IF NOT EXISTS flight_template ("
    "flight_id TEXT PRIMARY KEY,"
    "airline TEXT NOT NULL,"
    "priority TEXT NOT NULL," 
    "departure_city TEXT NOT NULL,"
    "arrival_city TEXT NOT NULL,"
    "departure_time TEXT,"
    "arrival_time TEXT NOT NULL,"
    "status TEXT NOT NULL,"
    "duration INTEGER,"
    "runway INTEGER,"
    "crew_id TEXT,"
    "FOREIGN KEY (crew_id) REFERENCES crew(crew_id) ON DELETE SET NULL ON UPDATE CASCADE)";

    rc = sqlite3_exec(db, create_flight_template, NULL, NULL, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Insert Error: %s\n", err_msg ? err_msg : "Unknown error");
        sqlite3_free(err_msg);
    }

  const char *flight="CREATE TABLE IF NOT EXISTS flights("
    "flight_id TEXT PRIMARY KEY,"
    "flight_date TEXT NOT NULL,"
    "airline TEXT NOT NULL,"
    "priority TEXT NOT NULL," 
    "departure_city TEXT NOT NULL,"
    "arrival_city TEXT NOT NULL,"
    "departure_time TEXT,"
    "arrival_time TEXT NOT NULL,"
    "status TEXT NOT NULL,"
    "duration INTEGER,"
    "runway INTEGER,"
    "crew_id TEXT,"
    "FOREIGN KEY (crew_id) REFERENCES crew(crew_id) ON DELETE SET NULL ON UPDATE CASCADE)";
  rc=sqlite3_exec(db,flight,0,0,&err_msg);
  if(rc!=SQLITE_OK)
  {
    fprintf(stderr, "Error Message: %s\n", err_msg ? err_msg : "Unknown error");
    sqlite3_free(err_msg);
  }
  else
  {
    printf("flight table created successfully");
  }

  const char *crew="CREATE TABLE IF NOT EXISTS crew("
    "crew_id TEXT PRIMARY KEY,"
    "pilot TEXT NOT NULL,"
    "attendant1 TEXT NOT NULL,"
    "attendant2 TEXT NOT NULL,"
    "attendant3 TEXT NOT NULL,"
    "attendant4 TEXT NOT NULL,"
    "attendant5 TEXT NOT NULL,"
    "last_assigned_time TEXT,"
    "hours_worked INTEGER,"
    "assigned_flight_id TEXT NULL,"
    "duty_hours INTEGER DEFAULT 0,"
    "status TEXT DEFAULT 'Available',"
    "FOREIGN KEY (assigned_flight_id) REFERENCES flights(flight_id) ON DELETE SET NULL ON UPDATE CASCADE)";
  rc=sqlite3_exec(db,crew,0,0,&err_msg);
  if(rc!=SQLITE_OK)
  {
    fprintf(stderr, "Error Message: %s\n", err_msg ? err_msg : "Unknown error");
    sqlite3_free(err_msg);
  }
  else
  {
    printf("crew table created successfully");
  }
  
  char *insert_flights = "INSERT OR IGNORE INTO flight_template VALUES  "
    "('AI101', 'Air India', 'Domestic', 'Chennai','Delhi', '00:30', '03:30','departure', 3, 1, NULL),"
    "('SA201', 'Singapore airlines', 'International', 'Singapore','Chennai', '21:00', '01:00', 'arrival', 4, 2, NULL),"
    "('IG101', 'IndiGo', 'Domestic','Chennai','Bengaluru', '01:00', '02:00', 'departure', 1, 3,NULL),"
    "('AI102', 'Air India','International', 'Chennai','London', '01:00', '22:00', 'departure', 11, 1, NULL),"
    "('SA101', 'Singapore airlines', 'International', 'Chennai','Singapore', '01:00', '04:00', 'departure', 4, 2, NULL),"
    "('IG102', 'IndiGo','Domestic', 'Chennai','Mumbai', '01:20', '05:00', 'departure', 2, 1, NULL),"
    "('SL101', 'SriLankan Airlines', 'International', 'Colombo','Chennai', '13:00', '15:00', 'arrival', 2, 1, NULL),"
    "('IG201', 'IndiGo','Domestic', 'Bengaluru','Chennai', '16:00', '17:00', 'arrival', 1, 2, NULL),"
    "('SL201', 'SriLankan Airlines', 'International', 'Chennai','Colombo', '17:00', '19:00', 'departure', 2, 3, NULL),"
    "('AI201', 'Air India','Domestic', 'Delhi','Chennai', '17:00', '20:00', 'arrival', 3, 1, NULL),"
    "('IG202', 'IndiGo', 'Domestic','Mumbai','Chennai', '19:00', '21:00', 'arrival', 2, 2, NULL),"
    "('AI202', 'Air India',  'International','London','Chennai', '00:00', '23:00', 'arrival', 11, 3, NULL);";
    
  rc=sqlite3_exec(db,insert_flights,0,0,&err_msg);
  if(rc!=SQLITE_OK)
  {
    fprintf(stderr, "Error Message: %s\n", err_msg ? err_msg : "Unknown error");
    sqlite3_free(err_msg);
  }
  else
  {
    printf("flights table updated successfully");
  }

  const char *insert_daily_flights = "INSERT INTO flights SELECT flight_id,  date('now'), airline, priority, departure_city, arrival_city, departure_time, arrival_time, status, duration, runway, crew_id FROM flight_template;";
  const char *create_runway = "CREATE TABLE IF NOT EXISTS runway(" 
  "runway_id INTEGER PRIMARY KEY ," 
  "status TEXT NOT NULL DEFAULT 'AVAILABLE'," 
  "current_flight TEXT);";

  rc = sqlite3_exec(db, insert_daily_flights, NULL, NULL, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Daily Insert Error: %s\n", err_msg ? err_msg : "Unknown error");
        sqlite3_free(err_msg);
    }

    rc = sqlite3_exec(db, create_runway, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Runway Error: %s\n", err_msg ? err_msg : "Unknown error");
        sqlite3_free(err_msg);
    }

  char *insert_crew = "INSERT OR IGNORE INTO crew VALUES  "
    "('CRW01', 'Ella', 'Cora','Emma', 'Esther', 'Hannah','Hope', NULL, 0, NULL, 0, 'Available'),"
    "('CRW02', 'John', 'Laura','jannani', 'lekha', 'priya', 'suresh', NULL, 0, NULL, 0, 'Available'),"
    "('CRW03', 'Kiran', 'Minaksi','kichhu', 'renuka', 'shaji', 'maya', NULL, 0, NULL, 0, 'Available'),"
    "('CRW04', 'Laura','mani', 'mena', 'sanjana', 'kripa','padma', NULL, 0, NULL, 0, 'Available'),"
    "('CRW05', 'Prem Kumar', 'riya', 'rohan', 'rahul', 'rithik','krithik', NULL , 0, NULL, 0, 'Available'),"
    "('CRW06', 'Jonnhy', 'arun', 'varun', 'tarun', 'marun','karun',NULL, 0, NULL, 0, 'Available'),"
    "('CRW07', 'Girish', 'ramesh', 'suresh', 'mahaesh', 'mannesh','taneesh', NULL, 0, NULL, 0, 'Available'),"
    "('CRW08', 'Naresh', 'miya', 'tiya', 'kiya', 'jiya','niya', NULL,0, NULL, 0, 'Available'),"
    "('CRW09', 'vichu',  'uyir', 'ulagu', 'umesh', 'dinesh','kamesh', NULL, 0, NULL, 0, 'Available'),"
    "('CRW10', 'Nithya',  'danush', 'kamal', 'rajini', 'vijay','ajith', NULL, 0, NULL, 0, 'Available')";
    
  rc=sqlite3_exec(db,insert_crew,0,0,&err_msg);
  if(rc!=SQLITE_OK)
  {
    fprintf(stderr, "Error Message: %s\n", err_msg ? err_msg : "Unknown error");
    sqlite3_free(err_msg);
  }
  else
  {
    printf("crew table updated successfully");
  }
  sqlite3_close(db);

}

