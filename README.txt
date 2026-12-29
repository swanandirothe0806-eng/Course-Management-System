COURSE MANAGEMENT PORTAL - MODULAR C PROJECT
=============================================

FILES
-----
1. course.c       - Course Management submenu and course functions
2. student.c      - Student Management submenu and student functions
3. registration.c - Course Registration and Waiting List functions
4. reports.c      - Reports, analytics and student activity history
5. undo_save.c    - Undo stack, shared linked-list helpers, input helpers,
                    file loading/saving, and Save All Records
6. main.c         - Main function, startup loading, main menu and exit
7. portal.h       - Shared structures, global declarations and prototypes

COMPILE
-------
GCC (Windows MinGW):
gcc main.c course.c student.c registration.c reports.c undo_save.c -o portal.exe

GCC (Linux/macOS):
gcc -std=c99 main.c course.c student.c registration.c reports.c undo_save.c -o portal

RUN
---
Windows:
portal.exe

Linux/macOS:
./portal

IMPORTANT
---------
- Keep all seven files in the same folder.
- Run the program from the folder where you want the .dat data files to be stored.
- The program creates/uses courses.dat, students.dat, registrations.dat,
  waitinglist.dat, counters.dat and history.dat.
- portal.h is required by all .c files. Do not remove it.
- The source was split into modules while preserving the original functions and
  program flow. It was successfully compiled with GCC using the command above.
