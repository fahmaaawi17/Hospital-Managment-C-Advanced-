#pragma once
#ifndef COMMON_H
#define COMMON

#define MAX_VISITS 10

typedef struct Doc {
    char* name;
    char nLicense[8];
    int nPatients;
} Doc;

typedef struct Date {
    int year;
    int month;
    int day;
    int hour;
    int min;
} Date;

typedef struct Visit {
    Date tArrival;
    Date tDismissed;
    float duration;
    Doc* doctor;
    char* vSummary;
} Visit;

typedef struct Patient {
    char* name;
    char ID[11];
    char allergies;
    Visit* visits[MAX_VISITS];
    int nVisits;
} Patient;

#endif