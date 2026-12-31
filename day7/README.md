# New concept: File handling in C

## Student Attendance Tracker

This command line program saves attendance to `attendance.txt`, so records remain available after closing the program.

## Run

Install a C compiler such as GCC. In this folder:

```sh
gcc -std=c11 -Wall -Wextra attendance.c -o attendance
```

On Windows run `./attendance.exe`; on Linux or macOS run `./attendance`.

Choose 1 to record attendance, 2 to view records, or 3 for a date summary. Use YYYY-MM-DD for dates and P or A for status. Duplicate student IDs on the same date are rejected.

## How it works

Records use date|student ID|name|status. The program uses fopen, fgets, fprintf and fclose to read and write the file in the current directory. Use fictional student details in public demonstrations.

## Credit

Prepared with AI assistance. Review the code and adapt it to your needs before submitting.
