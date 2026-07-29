#pragma once

#ifndef PLINE_H
#define PLINE

#include "common.h"

typedef struct pInLine {
    Patient* lpatient;
    struct pInLine* next;
} pInLine;

void enqueuePatient(pInLine** pLine, Patient* patient);
Patient* dequeuePatient(pInLine** pLine);
void displayQueue(pInLine* pLine);
void movePatientToFront(pInLine** pLine, char ID[]);

#endif