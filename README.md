# Air Traffic Scheduling System  

A C-based project that simulates **air traffic scheduling** using **SQLite** as the database backend.  
It allows managing runways, crew, delays, and real-time events with a simple command-line interface.  

---

## Requirements  

- **C Compiler**: Install [TDM-GCC](https://jmeubank.github.io/tdm-gcc/) or [MinGW](https://sourceforge.net/projects/mingw/).  
- **SQLite**: [Download here](https://www.sqlite.org/download.html)  
  - Extract SQLite package  
  - Place the required DLL files in your project folder  

---

##  Setup Instructions  

### 1. Create the Database  

Open **Command Prompt** in the project directory.  

Compile `db.c` with SQLite:  
```bash
gcc -o db.exe db.c sqlite3.c -I "<path_to_project_directory>"
```

Run it:  
```bash
./db
```

A database file `air_traffic.db` will be created in your project folder.  

---

### 2. Compile and Run the Project  

Still inside the project directory, compile all source files:  
```bash
gcc user_interface.c database.c runway.c delay.c crew.c real_events.c sqlite3.c -o user_interface -I "<path_to_project_directory>"
```

Run the program:  
```bash
./user_interface
```

---

## Project Structure  

```
├─ src/
│  ├─ crew.c / crew.h
│  ├─ delay.c / delay.h
│  ├─ runway.c / runway.h
│  ├─ database.c / database.h
│  ├─ real_events.c / real_events.h
│  ├─ user_interface.c
│  └─ db.c
├─ docs/
│  ├─ AIR_TRAFFIC_REPORT.pdf
│  ├─ POSTER.jpeg
├─ README.md
```

---

## Features  

- Database-driven air traffic scheduling  
- Runway and crew management  
- Delay tracking and resolution  
- Handles real-time events via SQLite  

---

## Notes  

- Ensure SQLite is correctly installed before compiling.  
- Only **source code files** and **sample DB schema** are provided. Precompiled binaries and SQLite engine files are excluded.  
