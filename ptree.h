#pragma once

#ifndef PTREE_H
#define PTREE

#include "common.h"

typedef struct pInTree {
    Patient tpatient;
    struct pInTree* right;
    struct pInTree* left;
} pInTree;

void insertPatient(pInTree** pTree, Patient patient);
pInTree* searchPatient(pInTree* pTree, char ID[]);
void displayPatient(Patient patient);
void displayAllPatients(pInTree* pTree);
void deletePatient(pInTree** pTree, char ID[]);
void removePatientOption();
void displayVisitsInReverse(Visit* visits[], int nVisits);
void displayPatientList(pInTree* pTree);

#endif