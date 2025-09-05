#include <stdio.h>
#include "database.h"
#include "runway.h"
#include "delay.h"
#include "crew.h"

int main()
{
  int choice,ch;
  sqlite3 *db;

  if (open_database(&db)) return 1;
  printf("\tWELCOME TO AIR TRAFFIC SCHEDULING SYSTEM\n\n");

  while (1)
  {
    printf("\n\nMENU:\n");
    printf("1. Display schedule\n2. Runway assignment\n3. crew assignment\n4. Exit the system\n");
    printf("Enter your choice (1/2/3/4): ");
    scanf("%d", &choice);

    if (choice == 1)
        display_schedule(db);
    else if (choice == 2)
        assign_runway(db);
    else if (choice == 3){
      while (1) 
      {
          printf("\nCREW MENU:\n");
          printf("1. Add Crew \n2. Assign Crew \n3. Available Crew  \n4. All crew assignments \n5. Go Back \n");
          printf("Enter your choice : ");
          scanf("%d", &ch);
      
          if (ch == 1)
              add_crew_member(db);
          else if (ch == 2) {
              assign_crew_to_flight(db);
          }
          else if (ch == 3)
              display_available_crew(db); 
          else if (ch == 4)
              display_entire_crew(db);
          else if (ch == 5)
              break;
          else
              printf(" Invalid choice. \n");
      }
      
    }else if(choice==4){
      printf("\nThank you!\n");
      break;
    }else{
      printf("\nInvalid choice.\n");
    }
    
  }

  close_database(db);
  return 0;
}
