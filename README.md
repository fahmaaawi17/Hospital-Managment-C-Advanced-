# Emergency Room / Hospital Management System (C)

A console-based emergency-room management system written in C, built as a Data Structures & Algorithms final project. Manages patients, doctors, and a triage line using custom linked lists and a binary tree, with file-based persistence.

## Features

- Admit patients and place them in a triage line (queue) for treatment
- Store and search patients by ID using a binary search tree
- Manage doctors with a linked list; search by name or license number
- Assign doctors to patients and list a doctor's patients
- Allergy checking for admitted patients
- Advance and discharge patients from the line, updating all records
- Load and save state to text files (patients, doctors, line)

## Data structures

- **Binary tree** (`ptree.h`) — patient storage indexed by ID
- **Linked list** (`pline.h`) — the emergency triage line
- **Linked list** — doctor registry
- Shared types in `common.h`

## Getting started

Open `Final_Project_DSA.sln` in Visual Studio, or compile the sources directly:

```
gcc Final_Project_DSA.c -o er
./er
```

Sample data is provided in `Patients.txt`, `Doctors.txt`, and `Line.txt` (fictional data).

## Author

Ibrahim Fahmawi — Computer Engineering student, Ruppin Academic Center.
