# Patient Alert System

A C++ hospital monitoring program, extended with five design patterns. It loads patients from a database and from a file, works out each patient's alert level from newly recorded vital signs using a separate rule for each disease, and notifies hospital and GP systems as soon as a patient's alert level turns red.

Built for the Design Patterns with C++ course at the University of South Australia in 2026, on a starter project provided by the course. The first commit is that starter project. The twelve commits after it are mine.

## What I added

| Pattern | Where | Why |
|---|---|---|
| Adapter | `PatientFileLoaderAdapter` | The file loader had a different interface from the database loader |
| Composite | `CompositePatientLoader` | Load from the database and a file through one loader, switched in one line |
| Strategy | `AlertLevelStrategy`, one class per disease | Each disease has its own alert rule, and a new disease needs no change to `Patient` |
| Factory | `makeAlertLevelStrategyFor` | Picks the right strategy for a patient's diagnosis |
| Observer | `PatientObserver`, with hospital and GP observers | Alerts go out the moment a level changes |

Ownership uses `std::unique_ptr` for the loaders and the alert strategies.

## Build and run

On Windows, open `PatientSystem.sln` in Visual Studio and run it.

On Linux:

```sh
g++ -std=c++20 -Wall -o patients PatientSystem/*.cpp
cd PatientSystem && ../patients
```

`patients.txt` holds the sample patients.
