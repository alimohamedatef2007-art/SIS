# SIS — Student Information System

A console-based Student Information System written in C++. Built as a learning project to practice structs, arrays, file I/O, string handling, and menu-driven program design.

## Features

- **Student management**: add students (with input validation for name, national ID, gender, phone, program, and academic level), auto-generated student IDs, search by ID/name/national ID, and list all students sorted by ID, name, or GPA.
- **Course management**: view course listings (add/update/delete are scaffolded).
- **Grades management**: view grade listings (entry, GPA calculation, and transcript generation are scaffolded).
- **Persistence**: student records are saved to and loaded from `students.txt` on exit/startup.

Some menu options (course/grade entry, updating/deleting students, GPA calculation, transcripts) are stubbed out as placeholders for future work.

## Tech used

- **Language**: C++ (C++14/17, uses `<iostream>`, `<fstream>`, `<cstring>`, `<cctype>`, `<iomanip>`)
- **IDE/Build**: Visual Studio (solution/project files included: `SIS.sln`, `SIS.vcxproj`)

## How to run

### Visual Studio (Windows)
1. Open `SIS.sln` in Visual Studio.
2. Build and run (F5) — targets x64 Debug by default.

### Command line (g++)
```bash
g++ -std=c++17 -o SIS SIS.cpp
./SIS
```

The program reads/writes `students.txt` in the working directory, so run it from the project folder.

## Data note

`students.txt` in this repo contains sample/placeholder student records used for testing, not real personal data.
