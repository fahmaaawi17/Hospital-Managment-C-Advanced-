#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "ptree.h"
#include "pline.h"

#define MAX_BUFFER_SIZE 256
#define MAX_PATIENTS 4
#define MAX_DOCTORS 10
#define MAX_ALLERGIES 8

typedef struct DocNode {
    Doc doctor;
    struct DocNode* next;
} DocNode;

pInTree* pTree = NULL;
pInLine* pLine = NULL;
DocNode* pDoc = NULL;

int isValidID(char* id);
void trimSpaces(char* str);
void insertDoctor(DocNode** pDoc, Doc doctor);
DocNode* searchDoctor(DocNode* pDoc, char nameOrLicense[]);
void displayDoctor(Doc doctor);
void displayAllDoctors(DocNode* pDoc);
void assignDoctorToPatient(Patient* patient, DocNode* pDoc);
void parseDate(const char* str, Date* date);
void parseDuration(const char* str, float* duration);
Patient* readPatientsFromFile(const char* filename, int* numPatients);
void loadPatients(pInTree** pTree);
void loadDoctors(DocNode** pDoc);
void loadLine(pInLine** pLine);
void updateFiles(pInTree* pTree, pInLine* pLine, DocNode* pDoc);
void displayError(int errorCode);
int validateInput(int inputType, char input[]);
void* allocateMemory(size_t size);
void freeMemory(void* ptr);
void admitPatient();
void checkPatientAllergies();
void displayAllPatients1();
void displayAllAdmissions();
void displayPatientsInLine();
void advancePatientInLine();
void displayAllDoctors1();
void displayPatientsOfDoctor(pInTree* pTree, char* license);
void dischargePatient(pInTree** pTree, pInLine** pLine,DocNode** pDoc, char ID[]);
void freeAllPatients(pInTree* pTree);
void freeAllPatientsInLine(pInLine* pLine);
void freeAllDoctors(DocNode* pDoc);
void closeHospital();
void capitalizeFirstLetter(char* str);
void saveData();
void displayMenu();
void mainMenu();
void initEmergencyRoom();
void clearFiles();
void displayPatientIDName(pInLine* pLine);


int main() 
{
    initEmergencyRoom();
    mainMenu();
    return 0;
}

// Helper function to handle allergies
char encodeAllergies(const char* str) {
    char allergy = 0;
    char* context;
    char* token = strtok_s((char*)str, ",", &context);
    while (token != NULL) {
        // Remove trailing newline characters
        size_t len = strlen(token);
        if (len > 0 && token[len - 1] == '\n') {
            token[len - 1] = '\0';
        }

        if (strcmp(token, "Penicillin") == 0) {
            allergy |= 1;
        }
        else if (strcmp(token, "Sulfa") == 0) {
            allergy |= 2;
        }
        else if (strcmp(token, "Opioids") == 0) {
            allergy |= 4;
        }
        else if (strcmp(token, "Anesthetics") == 0) {
            allergy |= 8;
        }
        else if (strcmp(token, "Eggs") == 0) {
            allergy |= 16;
        }
        else if (strcmp(token, "Latex") == 0) {
            allergy |= 32;
        }
        else if (strcmp(token, "Preservatives") == 0) {
            allergy |= 64;
        }
        token = strtok_s(NULL, ",", &context);
    }
    return allergy;
}

// Function to insert a new patient into the BST
void insertPatient(pInTree** pTree, Patient patient) {
    if (*pTree == NULL) {
        *pTree = (pInTree*)malloc(sizeof(pInTree)); // Correct casting and assignment
        // Assign the patient's data to the new node
        (*pTree)->tpatient = patient;
        // Initialize the left and right child pointers to NULL
        (*pTree)->left = NULL;
        (*pTree)->right = NULL;
    }
    else {
        if (strcmp(patient.ID, (*pTree)->tpatient.ID) < 0) {
            insertPatient(&(*pTree)->left, patient);
        }
        else if (strcmp(patient.ID, (*pTree)->tpatient.ID) > 0) {
            insertPatient(&(*pTree)->right, patient);
        }
    }
}

// Function to search for a patient in the BST
pInTree* searchPatient(pInTree* pTree, char ID[]) {
    // Base case: If the current node is NULL, the patient is not found
    if (pTree == NULL) {
        return NULL;
    }
    // Compare the provided ID with the ID of the current node's patient by searching left and right subtree
    if (strcmp(ID, pTree->tpatient.ID) < 0) {
        return searchPatient(pTree->left, ID);
    }
    else if (strcmp(ID, pTree->tpatient.ID) > 0) {
        return searchPatient(pTree->right, ID);
    }
    else {
        // If the provided ID matches the current node's ID,
        return pTree;
    }
}

// Function to display the details of a patient
void displayPatient(Patient patient) {
    printf("\n-------------------------\n");
    printf("Name: %s\n", patient.name);
    printf("ID: %s\n", patient.ID);
    printf("Allergies: ");
    // Check if the patient has no recorded allergies
    if (patient.allergies == 0) {
        printf("NONE");
    }
    else {
        // If the patient has allergies, check each possible allergy
        // Each allergy is represented by a bit in the allergies integer
        if (patient.allergies & 1) printf("PENICILLIN ");
        if (patient.allergies & 2) printf("SULFA ");
        if (patient.allergies & 4) printf("OPIOIDS ");
        if (patient.allergies & 8) printf("ANESTHETICS ");
        if (patient.allergies & 16) printf("EGGS ");
        if (patient.allergies & 32) printf("LATEX ");
        if (patient.allergies & 64) printf("PRESERVATIVES ");
    }
    printf("\n-------------------------\n");
    printf("\n");
}

// Function to display all patients in the BST
void displayAllPatients(pInTree* pTree) {
    if (pTree == NULL) {
        return;
    }
    displayAllPatients(pTree->left);
    displayPatient(pTree->tpatient);
    displayAllPatients(pTree->right);
}


//helping functions to work this out
void freePatientNode(pInTree* node) {
    if (node->tpatient.nVisits > 0) {
        for (int i = 0; i < node->tpatient.nVisits; i++) {
            freeMemory(node->tpatient.visits[i]->vSummary);
            freeMemory(node->tpatient.visits[i]);
        }
    }
    freeMemory(node->tpatient.name);
    freeMemory(node);
}

pInTree* findMin(pInTree* node) {
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

// Function to delete a patient from the BST
void deletePatient(pInTree** pTree, char ID[]) {
    if (*pTree == NULL) {
        return;
    }
    if (strcmp(ID, (*pTree)->tpatient.ID) < 0) {
        deletePatient(&(*pTree)->left, ID);
    }
    else if (strcmp(ID, (*pTree)->tpatient.ID) > 0) {
        deletePatient(&(*pTree)->right, ID);
    }
    else {
        //print the data inside the pTree
        //displayPatient((*pTree)->tpatient);

        // Case 1: Node with no children
        if ((*pTree)->left == NULL && (*pTree)->right == NULL) {
            freePatientNode(*pTree);
            *pTree = NULL;
        }
        // Case 2: Node with one child
        else if ((*pTree)->left == NULL) {
            pInTree* temp = (*pTree)->right;
            freePatientNode(*pTree);
            *pTree = temp;
        }
        else if ((*pTree)->right == NULL) {
            pInTree* temp = (*pTree)->left;
            freePatientNode(*pTree);
            *pTree = temp;
        }
        // Case 3: Node with two children
        else {
            pInTree* temp = findMin((*pTree)->right);
            // Instead of copying the patient data, swap the nodes
            Patient tempPatient = (*pTree)->tpatient;
            (*pTree)->tpatient = temp->tpatient;
            temp->tpatient = tempPatient;
            deletePatient(&(*pTree)->right, temp->tpatient.ID);
        }
    }
}


// specifically for option number 11 from menu
void removePatientOption() {

    printf("List of patients:\n");
    // Call a function to display the list of patients from the BST
    displayPatientList(pTree);
    printf("\n");
    char ID[11];

    int valid = 0;

    //validation for the patient's ID.
    while (!valid) {
        printf("Enter the patient's ID: ");
        scanf_s(" %10s", ID, (unsigned)_countof(ID));

        //checking the correct length of the ID.
        if (isValidID(ID)) {
            valid = 1;
        }
        else {
            printf("Invalid ID. Please enter a 9-digit numeric ID.\n");
        }
    }

    // Search for the patient in the tree
    pInTree* patientNode = searchPatient(pTree, ID);
    if (patientNode == NULL) {
        displayError(2); // Patient not found
        return;
    }

    // Remove the patient from the queue if present
    pInLine* temp = pLine;
    pInLine* prev = NULL;

    // Traverse the queue to find the patient
    while (temp != NULL && strcmp(temp->lpatient->ID, ID) != 0) {
        prev = temp;
        temp = temp->next;
    }

    // If patient is found in the queue
    if (temp != NULL) {
        // If patient is the first in the queue
        if (prev == NULL) {
            pLine = temp->next;
        }
        else {
            prev->next = temp->next;
        }
        freeMemory(temp);
    }

    // Check if the patient has any visits
    if (patientNode->tpatient.nVisits == 0) {
        deletePatient(&pTree, ID);
        printf("No visits to remove, patient deleted: %s\n", ID);
    }
    else {

        // For decrementing patients of all visited doctors
        for (int i = 0; i < patientNode->tpatient.nVisits; i++)
        {
            patientNode->tpatient.visits[i]->doctor->nPatients--;
        }

        // Remove the last visit
        freeMemory(patientNode->tpatient.visits[patientNode->tpatient.nVisits - 1]->vSummary);
        freeMemory(patientNode->tpatient.visits[patientNode->tpatient.nVisits - 1]);
        patientNode->tpatient.nVisits--;
        
        // If no more visits, delete the patient from the tree
        if (patientNode->tpatient.nVisits == 0) {
            deletePatient(&pTree, ID);
            printf("All visits removed, patient deleted: %s\n", ID);
        }
        else {
            printf("Visit removed for patient: %s\n", ID);
        }
    }

}

// Function to add a patient to the queue
void enqueuePatient(pInLine** pLine, Patient* patient) {
    pInLine* newPatient = (pInLine*)malloc(sizeof(pInLine));
    newPatient->lpatient = patient;
    // Initialize the next pointer of the new node to NULL
    newPatient->next = NULL;
    if (*pLine == NULL) {
        // Make the new node the first node (head) of the queue
        *pLine = newPatient;
    }
    else {
        pInLine* temp = *pLine;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        // Link the new node to the end of the queue
        temp->next = newPatient;
    }
   
}

// Function to remove a patient from the queue
Patient* dequeuePatient(pInLine** pLine) {
    if (*pLine == NULL) {
        printf("Queue is empty.\n");
        return NULL;
    }
    pInLine* temp = *pLine;
    *pLine = (*pLine)->next;
    Patient* patient = temp->lpatient;
    freeMemory(temp);
    printf("Patient removed from queue: %s\n", patient->ID);
    return patient;
}

// Function to display all patients in the queue
void displayQueue(pInLine* pLine) {
    if (pLine == NULL) {
        printf("Queue is empty.\n");
        return;
    }

    while (pLine != NULL) {
        // Get the patient data from the current node
        Patient* patient = pLine->lpatient;

        printf("\n-------------------------\n");
        printf("Name: %s\n", patient->name);
        printf("ID: %s\n", patient->ID);

        // Print current visit details if available
        if (patient->nVisits > 0) {
            Visit* currentVisit = patient->visits[patient->nVisits - 1];
            if (currentVisit != NULL) {
                // If the visit record is valid, display its details
                printf("Arrival in ER: %d/%d/%d %02d:%02d\n",
                    currentVisit->tArrival.year,
                    currentVisit->tArrival.month,
                    currentVisit->tArrival.day,
                    currentVisit->tArrival.hour,
                    currentVisit->tArrival.min);
                printf("Dismissed: %d/%d/%d %02d:%02d\n",
                    currentVisit->tDismissed.year,
                    currentVisit->tDismissed.month,
                    currentVisit->tDismissed.day,
                    currentVisit->tDismissed.hour,
                    currentVisit->tDismissed.min);
                printf("Duration: %.2f hours\n", currentVisit->duration);
                if (currentVisit->doctor != NULL) {
                    printf("Doctor: %s\n", currentVisit->doctor->name);
                }
                else {
                    printf("Doctor: Not assigned\n");
                }
                printf("Summary: %s\n", currentVisit->vSummary ? currentVisit->vSummary : "No summary available");
            }
            else {
                printf("No valid visit record found for this patient.\n");
            }
        }
        else {
            printf("No visit records found for this patient.\n");
        }

        printf("\n-------------------------\n");
        // Move to the next patient in the queue
        pLine = pLine->next;
    }
}

// Function to move a patient to the front of the queue
void movePatientToFront(pInLine** pLine, char ID[]) {
    if (*pLine == NULL) {
        printf("Error: The queue is empty.\n");
        return;
    }
    if (strcmp(ID, (*pLine)->lpatient->ID) == 0) {
        printf("The patient is already at the front of the queue.\n");
        return;
    }
    pInLine* temp = *pLine;
    // Traverse the queue to find the node before the target patient
    while (temp->next != NULL && strcmp(ID, temp->next->lpatient->ID) != 0) {
        temp = temp->next;
    }
    if (temp->next == NULL) {
        printf("Error: Patient with ID %s not found in the queue.\n", ID);
        return;
    }
    // Extract the node of the patient to move
    pInLine* patient = temp->next;
    // Remove the patient node from its current position
    temp->next = temp->next->next;
    patient->next = *pLine;
    *pLine = patient;
    printf("Patient with ID %s moved to the front of the queue.\n", ID);

    // Display the updated queue
    displayPatientIDName(*pLine);
}

// Function to insert a new doctor into the linked list
void insertDoctor(DocNode** pDoc, Doc doctor) {
    DocNode* newDoctor = (DocNode*)malloc(sizeof(DocNode));
    newDoctor->doctor = doctor;
    newDoctor->next = NULL;
    if (*pDoc == NULL) {
        *pDoc = newDoctor;
    }
    else {
        DocNode* temp = *pDoc;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newDoctor;
    }
}

// Function to search for a doctor in the linked list
DocNode* searchDoctor(DocNode* pDoc, char nameOrLicense[]) {
    if (pDoc == NULL) {
        return NULL;
    }

    // Create temporary buffers to store trimmed strings
    char trimmedNameOrLicense[MAX_BUFFER_SIZE];
    char trimmedNLicense[MAX_BUFFER_SIZE];

    // Copy and trim the strings
    strncpy_s(trimmedNameOrLicense, sizeof(trimmedNameOrLicense), nameOrLicense, _TRUNCATE);
    trimSpaces(trimmedNameOrLicense);  // Pass the array directly

    strncpy_s(trimmedNLicense, sizeof(trimmedNLicense), pDoc->doctor.nLicense, _TRUNCATE);
    trimSpaces(trimmedNLicense);  // Pass the array directly

    // Compare the trimmed strings
    if (strcmp(trimmedNameOrLicense, pDoc->doctor.name) == 0 || strcmp(trimmedNameOrLicense, trimmedNLicense) == 0) {
        return pDoc;
    }
    else {
        return searchDoctor(pDoc->next, nameOrLicense);
    }
}

// Function to display the details of a doctor
void displayDoctor(Doc doctor) {
    printf("\n-------------------------\n");
    printf("Name: %s\n", doctor.name);
    printf("License Number: %s\n", doctor.nLicense);
    printf("Number of Patients: %d\n", doctor.nPatients);
    printf("\n-------------------------\n");
}

// Function to display all doctors in the linked list
void displayAllDoctors(DocNode* pDoc) {
    if (pDoc == NULL) {
        return;
    }
    displayDoctor(pDoc->doctor);
    displayAllDoctors(pDoc->next);
}

// Function to assign a doctor to a patient
void assignDoctorToPatient(Patient* patient, DocNode* pDoc) {
    if (pDoc == NULL) {
        printf("No available doctors.\n");
        return;
    }

    DocNode* bestDoctor = NULL;
    int minPatients = INT_MAX;

    // Find the doctor with the smallest number of patients
    for (DocNode* currentDoc = pDoc; currentDoc != NULL; currentDoc = currentDoc->next) {
        int currentLoad = currentDoc->doctor.nPatients;
        if (currentLoad < minPatients) {
            minPatients = currentLoad;
            bestDoctor = currentDoc;
        }
    }

    // If no suitable doctor is found
    if (bestDoctor == NULL) {
        printf("No suitable doctor found.\n");
        return;
    }

    // Allocate a new visit if the patient has no visits yet
    if (patient->nVisits == 0) {
        patient->visits[0] = (Visit*)malloc(sizeof(Visit)); // Allocate space for the visit
        if (patient->visits[0] == NULL) {
            printf("Memory allocation failed.\n");
            return;
        }
        patient->visits[0]->doctor = &bestDoctor->doctor; // Assign the doctor to the new visit 
    }
    else {
        // Ensure there is space to add a new visit
        if (patient->nVisits >= MAX_VISITS) {
            printf("Cannot assign more visits to this patient. Maximum visits reached.\n");
            return;
        }
        // Assign the doctor to the current visit
        patient->visits[patient->nVisits - 1]->doctor = &bestDoctor->doctor;
    }

    // Update the number of patients for the chosen doctor
    bestDoctor->doctor.nPatients++;

    printf("Doctor %s assigned to patient %s\n", bestDoctor->doctor.name, patient->name);
}


// Helper function to load patient data from the file
void parseDate(const char* str, Date* date) {
    sscanf_s(str, "%d/%d/%d %d:%d", &date->day, &date->month, &date->year, &date->hour, &date->min);
}

void parseDuration(const char* str, float* duration) {
    int hours, minutes;
    sscanf_s(str, "%d:%d", &hours, &minutes);
    *duration = hours + minutes / 60.0;
}

Patient* readPatientsFromFile(const char* filename, int* numPatients) {
    FILE* file;
    if (fopen_s(&file, filename, "r") != 0) {
        perror("Failed to open file");
        return NULL;
    }

    Patient* patients = NULL;
    int patientCount = 0;
    char line[256];
    Patient* currentPatient = NULL;
    Visit* currentVisit = NULL;

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "========================")) {
            continue;
        }
        // Process lines starting with digits (indicating new patient)
        if (isdigit(line[0])) {
            char* start = strchr(line, '.');
            if (!start) {
                // If no '.' is found, skip the line
                continue;
            }
            start++;

            patientCount++;
            Patient* temp = (Patient*)realloc(patients, patientCount * sizeof(Patient));
            if (!temp) {
                perror("Failed to allocate memory for patients");
                free(patients);
                fclose(file);
                return NULL;
            }
            patients = temp;
            currentPatient = &patients[patientCount - 1];
            currentPatient->nVisits = 0;
            memset(currentPatient->visits, 0, sizeof(currentPatient->visits));

            // Parse patient details
            char* context;
            char* token = strtok_s(start, ";", &context);
            currentPatient->name = _strdup(token);
            if (!currentPatient->name) {
                perror("Failed to allocate memory for patient name");
                free(patients);
                fclose(file);
                return NULL;
            }
            token = strtok_s(NULL, ";", &context); // Get ID
            strncpy_s(currentPatient->ID, sizeof(currentPatient->ID), token, _TRUNCATE);
            token = strtok_s(NULL, ";", &context); // Get allergies
            currentPatient->allergies = encodeAllergies(token);
        }
        // Process visit arrival information
        else if (strstr(line, "Arrival:")) {
            if (!currentPatient) {
                perror("No current patient for visit");
                free(patients);
                fclose(file);
                return NULL;
            }
            currentPatient->nVisits++;
            if (currentPatient->nVisits > MAX_VISITS) {
                perror("Exceeded maximum number of visits");
                free(patients);
                fclose(file);
                return NULL;
            }
            currentVisit = (Visit*)malloc(sizeof(Visit));
            if (!currentVisit) {
                perror("Failed to allocate memory for visit");
                free(patients);
                fclose(file);
                return NULL;
            }
            currentPatient->visits[currentPatient->nVisits - 1] = currentVisit;
            // Parse arrival date and time
            char* context;
            char* token = strtok_s(line + 8, "\n", &context);
            parseDate(token, &currentVisit->tArrival);
        }
        // Process visit dismissal information
        else if (strstr(line, "Dismissed:")) {
            if (!currentVisit) {
                perror("No current visit for dismissal");
                free(patients);
                fclose(file);
                return NULL;
            }
            char* context;
            char* token = strtok_s(line + 10, "\n", &context);
            if (token && strlen(token) > 0) {
                parseDate(token, &currentVisit->tDismissed);
            }
            else {
                memset(&currentVisit->tDismissed, 0, sizeof(Date));
            }

        }
        // Process visit duration information
        else if (strstr(line, "Duration:")) {
            if (!currentVisit) {
                perror("No current visit for duration");
                free(patients);
                fclose(file);
                return NULL;
            }
            char* context;
            char* token = strtok_s(line + 9, "\n", &context);
            if (token && strlen(token) > 0) {
                currentVisit->duration = atof(token);
            }
            else {
                currentVisit->duration = 0;
            }
        }
        // Process visit doctor information
        else if (strstr(line, "Doctor:")) {
            if (!currentVisit) {
                perror("No current visit for doctor");
                free(patients);
                fclose(file);
                return NULL;
            }
            char* context;
            char* token = strtok_s(line + 7, "\n", &context);
            currentVisit->doctor = (Doc*)malloc(sizeof(Doc));
            if (!currentVisit->doctor) {
                perror("Failed to allocate memory for doctor");
                free(patients);
                fclose(file);
                return NULL;
            }
            currentVisit->doctor->name = _strdup(token);
            if (!currentVisit->doctor->name) {
                perror("Failed to allocate memory for doctor name");
                free(currentVisit->doctor);
                free(patients);
                fclose(file);
                return NULL;
            }
            // Find the doctor's license number and assign it
            DocNode* doctorNode = searchDoctor(pDoc, token); // Assuming pDoc is globally accessible
            if (doctorNode) {
                strncpy_s(currentVisit->doctor->nLicense, sizeof(currentVisit->doctor->nLicense), doctorNode->doctor.nLicense, _TRUNCATE);
            }
        }
        else if (strstr(line, "Summary:")) {
            if (!currentVisit) {
                perror("No current visit for summary");
                free(patients);
                fclose(file);
                return NULL;
            }
            char* context;
            char* token = strtok_s(line + 8, "\n", &context);

            if (token && strlen(token) > 0) {
                currentVisit->vSummary = _strdup(token);
                // Process visit summary information
                if (!currentVisit->vSummary) {
                    fprintf(stderr, "Failed to allocate memory for visit summary\n");
                    free(currentVisit->doctor->name);
                    free(currentVisit->doctor);
                    free(patients);
                    fclose(file);
                    return NULL;
                }
            }
            else {
                currentVisit->vSummary = _strdup(""); // Assign an empty string if the summary is empty
                if (!currentVisit->vSummary) {
                    fprintf(stderr, "Failed to allocate memory for empty summary\n");
                    free(currentVisit->doctor->name);
                    free(currentVisit->doctor);
                    free(patients);
                    fclose(file);
                    return NULL;
                }
            }
        }
    }

    fclose(file);
    *numPatients = patientCount;
    return patients;
}

// Function to load patient data from Patients.txt into the BST
void loadPatients(pInTree** pTree) {
    int numPatients;
    Patient* patients = readPatientsFromFile("Patients.txt", &numPatients);
    if (!patients) {
        displayError(4);
        return;
    }
    for (int i = 0; i < numPatients; i++) {
        insertPatient(pTree, patients[i]);
    }
    free(patients);
}

// Function to read doctors from file
Doc* readDoctorsFromFile(const char* filename, int* numDoctors) {
    FILE* file;
    if (fopen_s(&file, filename, "r") != 0) {
        perror("Failed to open file");
        return NULL;
    }
    Doc* doctors = NULL;
    int doctorCount = 0;
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Skip lines that are separators or headers
        if (strstr(line, "========================") || strstr(line, "Full Name")) {
            continue;
        }
        doctorCount++;
        Doc* temp = (Doc*)realloc(doctors, doctorCount * sizeof(Doc));
        if (!temp) {
            perror("Failed to allocate memory for doctors");
            free(doctors);
            fclose(file);
            return NULL;
        }
        doctors = temp;
        // Parse doctor details from the line
        char* context;
        char* token = strtok_s(line, ";", &context);
        doctors[doctorCount - 1].name = _strdup(token);
        if (!doctors[doctorCount - 1].name) {
            perror("Failed to allocate memory for doctor name");
            free(doctors);
            fclose(file);
            return NULL;
        }

        token = strtok_s(NULL, ";", &context);
        strcpy_s(doctors[doctorCount - 1].nLicense, sizeof(doctors[doctorCount - 1].nLicense), token);

        token = strtok_s(NULL, ";", &context);
        doctors[doctorCount - 1].nPatients = atoi(token);
    }
    fclose(file);
    *numDoctors = doctorCount;
    return doctors;
}

// Function to load doctor data from Doctors.txt into the linked list
void loadDoctors(DocNode** pDoc) {
    int numDoctors;
    Doc* doctors = readDoctorsFromFile("Doctors.txt", &numDoctors);
    if (!doctors) {
        displayError(5);
        return;
    }
    for (int i = 0; i < numDoctors; i++) {
        insertDoctor(pDoc, doctors[i]);
    }
    free(doctors);
}

char** readPatientsInLineFromFile(const char* filename, int* numPatients) {
    FILE* file;
    if (fopen_s(&file, filename, "r") != 0) {
        perror("Failed to open file");
        return NULL;
    }

    char** patients = NULL;
    int patientCount = 0;
    char line[256];

    fgets(line, sizeof(line), file);
    fgets(line, sizeof(line), file);
    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        char* id = strchr(line, '.');
        if (id) {
            id++;      // Move past the dot
            while (*id == ' ') id++;
        }
        else {
            id = line;
        }

        patientCount++;
        char** temp = (char**)realloc(patients, patientCount * sizeof(char*));
        if (!temp) {
            perror("Failed to allocate memory for patients");
            for (int i = 0; i < patientCount - 1; i++) {
                free(patients[i]);
            }
            free(patients);
            fclose(file);
            return NULL;
        }
        patients = temp;
        // Duplicate the patient ID and store it in the array
        patients[patientCount - 1] = _strdup(id);
        if (!patients[patientCount - 1]) {
            perror("Failed to allocate memory for patient ID");
            for (int i = 0; i < patientCount; i++) {
                free(patients[i]);
            }
            free(patients);
            fclose(file);
            return NULL;
        }
    }


    fclose(file);
    // Set the number of patients read
    *numPatients = patientCount;
    return patients;
}

// Function to load patient IDs from Line.txt into the queue
void loadLine(pInLine** pLine) {
    int numPatients;
    char** patientIDs = readPatientsInLineFromFile("Line.txt", &numPatients);
    if (!patientIDs) {
        return;
    }
    for (int i = 0; i < numPatients; i++) {
        char* newline = strchr(patientIDs[i], '\n');
        if (newline) {
            *newline = '\0';
        }
        // Search for the patient in the binary search tree using their ID
        pInTree* patientNode = searchPatient(pTree, patientIDs[i]);
        if (patientNode) {
            // If the patient is found, add them to the queue
            enqueuePatient(pLine, &(patientNode->tpatient));
        }
        free(patientIDs[i]);
    }
    free(patientIDs);
}

// Function to update the Patients.txt file
void updatePatientsFile(pInTree* pTree, FILE* file, int* sequence) {
    if (pTree == NULL) {
        return;
    }
    // Write the patient's allergies to the file
    fprintf(file, "%d.%s;%s;", (*sequence)++, pTree->tpatient.name, pTree->tpatient.ID);
    if (pTree->tpatient.allergies & 1) fprintf(file, "Penicillin,");
    if (pTree->tpatient.allergies & 2) fprintf(file, "Sulfa,");
    if (pTree->tpatient.allergies & 4) fprintf(file, "Opioids,");
    if (pTree->tpatient.allergies & 8) fprintf(file, "Anesthetics,");
    if (pTree->tpatient.allergies & 16) fprintf(file, "Eggs,");
    if (pTree->tpatient.allergies & 32) fprintf(file, "Latex,");
    if (pTree->tpatient.allergies & 64) fprintf(file, "Preservatives,");
    fprintf(file, "\n");
    fprintf(file, "\n");
    for (int i = 0; i < pTree->tpatient.nVisits; i++) {
        fprintf(file, "Arrival: %d/%d/%d %d:%d\n", pTree->tpatient.visits[i]->tArrival.day, pTree->tpatient.visits[i]->tArrival.month, pTree->tpatient.visits[i]->tArrival.year, pTree->tpatient.visits[i]->tArrival.hour, pTree->tpatient.visits[i]->tArrival.min);
        if (pTree->tpatient.visits[i]->tDismissed.year != -1) {
            fprintf(file, "Dismissed: %d/%d/%d %d:%d\n", pTree->tpatient.visits[i]->tDismissed.day, pTree->tpatient.visits[i]->tDismissed.month, pTree->tpatient.visits[i]->tDismissed.year, pTree->tpatient.visits[i]->tDismissed.hour, pTree->tpatient.visits[i]->tDismissed.min);
        }
        fprintf(file, "Duration: %.2f\n", pTree->tpatient.visits[i]->duration);
        fprintf(file, "Doctor: %s\n", pTree->tpatient.visits[i]->doctor->name);
        fprintf(file, "Summary: %s\n", pTree->tpatient.visits[i]->vSummary);
        fprintf(file, "\n");
    }
    fprintf(file, "================\n"); // Add separator after patient details
    // Recursively call the function for left and right subtrees
    updatePatientsFile(pTree->left, file, sequence);
    updatePatientsFile(pTree->right, file, sequence);
}

// Function to update the Line.txt file
void updateLineFile(pInLine* pLine, FILE* file, int sequence) {
    if (pLine == NULL) {
        return;
    }

    fprintf(file, "%d.%s\n", sequence, pLine->lpatient->ID);
    // Recursively process the next node in the queue with an incremented sequence number
    updateLineFile(pLine->next, file, sequence + 1);
}

// Function to update the Doctors.txt file
void updateDoctorsFile(DocNode* pDoc, FILE* file) {
    if (pDoc == NULL) {
        return;
    }
    // Write doctor details to the file
    updateDoctorsFile(pDoc->next, file);
    fprintf(file, "%s;%s;%d\n", pDoc->doctor.name, pDoc->doctor.nLicense, pDoc->doctor.nPatients);
}


// Updated function to call updateLineFile with initial sequence number
void updateFiles(pInTree* pTree, pInLine* pLine, DocNode* pDoc) {
    
    //printf("Nvisits: ");
    //printf(pTree->tpatient.nVisits);
    FILE* file;
    int seq = 1;
    // Open Patients.txt for writing
    if (fopen_s(&file, "Patients.txt", "w") != 0) {
        perror("Failed to open Patients.txt");
        return;
    }
    fprintf(file, "Name; ID; Allergies\n");
    fprintf(file, "================\n");
    // Update the Patients.txt file with patient details
    updatePatientsFile(pTree, file, &seq);
    fclose(file);

    if (fopen_s(&file, "Line.txt", "w") != 0) {
        perror("Failed to open Line.txt");
        return;
    }
    fprintf(file, "Patients' IDs in line\n");
    fprintf(file, "=====================\n");
    // Update the Line.txt file with patient IDs
    updateLineFile(pLine, file, 1); // Start sequence number from 1
    fclose(file);

    if (fopen_s(&file, "Doctors.txt", "w") != 0) {
        perror("Failed to open Doctors.txt");
        return;
    }
    fprintf(file, "Full Name; License Number; Number of Patients\n");
    fprintf(file, "=================================================\n");
    // Update the Doctors.txt file with doctor details
    updateDoctorsFile(pDoc, file);
    fclose(file);
}


// Function to display an error message with int errorcode number
void displayError(int errorCode) {
    switch (errorCode) {
    case 1:
        printf("Invalid choice. Please try again.\n");
        break;
    case 2:
        printf("Patient not found.\n");
        break;
    case 3:
        printf("Doctor not found.\n");
        break;
    case 4:
        printf("Failed to load patient data.\n");
        break;
    case 5:
        printf("Failed to load doctor data.\n");
        break;
    }
}

// Function to validate user input
int validateInput(int inputType, char input[]) {
    if (inputType == 1) {
        // Validate name (alphabetic and spaces only)
        for (int i = 0; i < strlen(input); i++) {
            if (!isalpha(input[i]) && input[i] != ' ') {
                return 0;
            }
        }
    }
    else if (inputType == 2) {
        // Validate ID (exactly 9 digits)
        if (strlen(input) != 9) {
            return 0;
        }
        for (int i = 0; i < 9; i++) {
            if (!isdigit(input[i])) {
                return 0;
            }
        }
    }
    else if (inputType == 3) {
        // Validate single digit between '0' and '7'
        if (strlen(input) != 1) {
            return 0;
        }
        if (input[0] != '0' && input[0] != '1' && input[0] != '2' && input[0] != '3' && input[0] != '4' && input[0] != '5' && input[0] != '6' && input[0] != '7') {
            return 0;
        }
    }
    else if (inputType == 4) {
        // Validate comma-separated list of known allergies
        const char* validAllergies[] = { "Penicillin", "Sulfa", "Opioids", "Anesthetics", "Eggs", "Latex", "Preservatives", "None"};
        int valid = 1;

        char inputCopy[MAX_BUFFER_SIZE];
        strcpy_s(inputCopy, sizeof(inputCopy), input);

        char* context = NULL;
        char* token = strtok_s(inputCopy, ",", &context);
        while (token != NULL) {
            int allergyFound = 0;
            for (int i = 0; i < sizeof(validAllergies) / sizeof(validAllergies[0]); i++) {
                if (strcmp(token, validAllergies[i]) == 0) {
                    allergyFound = 1;
                    break;
                }
            }
            if (!allergyFound) {
                valid = 0;
                break;
            }
            token = strtok_s(NULL, ",", &context);
        }
        return valid;
    }
    return 1;
}

// Function to allocate memory
void* allocateMemory(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        perror("Failed to allocate memory");
        exit(1);
    }
    return ptr;
}

// Function to free memory
void freeMemory(void* ptr) {
    if (ptr) {
        free(ptr);
    }
}

// Function to capitalize the first letter of the string and make the rest lowercase to take inputs for doctors and allergies
void capitalizeFirstLetter(char* str) {
    int newWord = 1; // Flag to indicate the start of a new word

    while (*str) {
        if (isspace((unsigned char)*str)) {
            newWord = 1;
        }
        else if (newWord) {
            *str = (char)toupper((unsigned char)*str);
            newWord = 0;
        }
        else {
            *str = (char)tolower((unsigned char)*str);
        }
        str++;
    }
}

// Function to admit a patient
void admitPatient(DocNode* pDoc, pInTree** pTree, pInLine** pLine) {
    // Check for available doctors in the emergency room
    if (pDoc == NULL) {
        printf("No available doctors in the emergency room.\n");
        return;
    }

    char ID[11];
    int valid = 0;

    // Validate the patient's ID
    while (!valid) {
        printf("Enter the patient's ID: ");
        scanf_s(" %10s", ID, (unsigned)_countof(ID));

        // Check the correct length of the ID
        if (isValidID(ID)) {
            valid = 1;
        }
        else {
            printf("Invalid ID. Please enter a 9-digit numeric ID.\n");
        }
    }

    pInTree* existingPatientNode = searchPatient(*pTree, ID);
    Patient* patient;

    if (existingPatientNode == NULL) {
        // New patient
        char name[MAX_BUFFER_SIZE];
        char allergiesStr[256];
        int validInput = 0;

        // Validate name
        while (!validInput) {
            printf("Enter the patient's name: ");
            scanf_s(" %[^\n]", name, (unsigned)_countof(name));
            if (validateInput(1, name)) {
                validInput = 1;
            }
            else {
                displayError(1);
            }
        }

        validInput = 0; // Reset for next input validation

        // Validate allergies
        while (!validInput) {
            printf("Enter the patient's allergies (comma-separated): ");
            scanf_s(" %[^\n]", allergiesStr, (unsigned)_countof(allergiesStr));

            // Convert the string as needed
            capitalizeFirstLetter(allergiesStr);

            // Validate the input
            if (validateInput(4, allergiesStr)) {
                validInput = 1;
            }
            else {
                printf("Invalid input for allergies. Please try again!\n");
            }
        }

        patient = (Patient*)malloc(sizeof(Patient));
        if (!patient) {
            perror("Failed to allocate memory for patient");
            return;
        }

        patient->name = _strdup(name);
        if (!patient->name) {
            perror("Failed to allocate memory for patient name");
            free(patient);
            return;
        }

        strcpy_s(patient->ID, sizeof(patient->ID), ID);
        patient->allergies = encodeAllergies(allergiesStr);
        patient->nVisits = 0;

        // Prompt for visit details
        Visit* newVisit = (Visit*)malloc(sizeof(Visit));
        if (!newVisit) {
            perror("Failed to allocate memory for visit");
            return;
        }

        printf("Enter the visit summary: ");
        char summary[MAX_BUFFER_SIZE];
        scanf_s(" %[^\n]", summary, (unsigned)_countof(summary));
        newVisit->vSummary = _strdup(summary);
        if (!newVisit->vSummary) {
            perror("Failed to allocate memory for visit summary");
            free(newVisit);
            return;
        }

        // Add the visit to the patient's visit array
        if (patient->nVisits < MAX_VISITS) {
            // Assign the current system time and date
            time_t t = time(NULL);
            struct tm tm;
            localtime_s(&tm, &t);
            newVisit->tArrival.day = tm.tm_mday;
            newVisit->tArrival.month = tm.tm_mon + 1;
            newVisit->tArrival.year = tm.tm_year + 1900;
            newVisit->tArrival.hour = tm.tm_hour;
            newVisit->tArrival.min = tm.tm_min;

            // Initialize dismissal time and duration
            newVisit->tDismissed.day = 0;
            newVisit->tDismissed.month = 0;
            newVisit->tDismissed.year = 0;
            newVisit->tDismissed.hour = 0;
            newVisit->tDismissed.min = 0;
            newVisit->duration = 0;
            patient->visits[patient->nVisits++] = newVisit;
        }
        else {
            printf("Maximum number of visits reached for this patient.\n");
            free(newVisit->vSummary);
            free(newVisit);
            return;
        }

        // Assign doctor to patient
        assignDoctorToPatient(patient, pDoc);
        insertPatient(pTree, *patient);
        printf("New patient admitted \n");
    }
    else {
        // Existing patient
        patient = &existingPatientNode->tpatient;

        pInLine* temp = *pLine;
        pInLine* prev = NULL;

        // Traverse the queue to find the patient
        while (temp != NULL && strcmp(temp->lpatient->ID, ID) != 0) {
            prev = temp;
            temp = temp->next;
        }

        // If patient is found in the queue, do not admit them!
        if (temp != NULL) {
            printf("\nPatient already exists in queue!\n");
            printf("Patient not admitted\n");
            return;
        }


        printf("Existing patient admitted: %s\n", patient->ID);

        // Prompt for visit details
        Visit* newVisit = (Visit*)malloc(sizeof(Visit));
        if (!newVisit) {
            perror("Failed to allocate memory for visit");
            return;
        }

        printf("Enter the visit summary: ");
        char summary[MAX_BUFFER_SIZE];
        scanf_s(" %[^\n]", summary, (unsigned)_countof(summary));
        newVisit->vSummary = _strdup(summary);
        if (!newVisit->vSummary) {
            perror("Failed to allocate memory for visit summary");
            free(newVisit);
            return;
        }



        // Add the visit to the patient's visit array
        if (patient->nVisits < MAX_VISITS) {
            // Assign the current system time and date
            time_t t = time(NULL);
            struct tm tm;
            localtime_s(&tm, &t);
            newVisit->tArrival.day = tm.tm_mday;
            newVisit->tArrival.month = tm.tm_mon + 1;
            newVisit->tArrival.year = tm.tm_year + 1900;
            newVisit->tArrival.hour = tm.tm_hour;
            newVisit->tArrival.min = tm.tm_min;

            // Initialize dismissal time and duration
            newVisit->tDismissed.day = 0;
            newVisit->tDismissed.month = 0;
            newVisit->tDismissed.year = 0;
            newVisit->tDismissed.hour = 0;
            newVisit->tDismissed.min = 0;
            newVisit->duration = 0;
            patient->visits[patient->nVisits++] = newVisit;
        }
        else {
            printf("Maximum number of visits reached for this patient.\n");
            free(newVisit->vSummary);
            free(newVisit);
            return;
        }
        assignDoctorToPatient(patient, pDoc);

    }




    // Place the patient at the end of the queue
    enqueuePatient(pLine, patient);
    //printf("nVisits: %d\n", patient->nVisits);
    printf("Patient visit recorded\n");
}



// Function to check a patient's allergies
void checkPatientAllergies() {

    printf("List of patients:\n");
    displayPatientList(pTree);

    printf("\n");

    char ID[11];
    printf("Enter the patient's ID: ");
    scanf_s(" %10s", ID, (unsigned)_countof(ID));
    if (!validateInput(2, ID)) {
        displayError(1);
        return;
    }
    pInTree* patientNode = searchPatient(pTree, ID);
    if (patientNode == NULL) {
        displayError(2);
        return;
    }
    displayPatient(patientNode->tpatient);
}

// Function to display all patients in the BST
void displayAllPatients1() {
    displayPatientIDName(pLine);
}

// Function to display all patients in the queue
void displayAllAdmissions() {

    char ID[10];
    int valid = 0;
    // Validate ID length
    while (!valid) {
        printf("Enter the patient's ID: ");
        scanf_s(" %10s", ID, (unsigned)_countof(ID));

        //checking the correct length of the ID.
        if (isValidID(ID)) {
            valid = 1;
        }
        else {
            printf("Invalid ID. Please enter a 9-digit numeric ID.\n");
        }
    }

    pInTree* patientNode = searchPatient(pTree, ID);
    if (patientNode == NULL) {
        displayError(2);
        return;
    }

    printf("\nDisplaying all visits for patient ID: %s, Name: %s\n", patientNode->tpatient.ID, patientNode->tpatient.name);
    displayVisitsInReverse(patientNode->tpatient.visits, patientNode->tpatient.nVisits);
}

// Function to display all patients in the queue
void displayPatientsInLine() {
    displayQueue(pLine);
}

// Function to display all doctors in the linked list
void displayAllDoctors1()
{
    displayAllDoctors(pDoc);
}


// Function to advance a patient in the queue
void advancePatientInLine() {
    displayPatientIDName(pLine);
    char ID[11];
    printf("Enter the patient's ID: ");
    scanf_s(" %10s", ID, (unsigned)_countof(ID));
    if (!validateInput(2, ID)) {
        displayError(1);
        return;
    }
    movePatientToFront(&pLine, ID);
    printf("Patient %s moved to the front of the queue.\n", ID);
}

// Function to display all patients assigned to a doctor
void displayPatientsOfDoctor(pInTree* pTree, char* doctorName) {
    // Initialize patientsDisplayed only once at the start of the function
    static int patientsDisplayed = 0;

    if (pTree == NULL) {
        // At the base case, return without doing anything
        return;
    }

    // Create a buffer to store the trimmed doctor's name
    char trimmedDoctorName[MAX_BUFFER_SIZE];

    // Copy and trim the doctor's name
    strncpy_s(trimmedDoctorName, sizeof(trimmedDoctorName), doctorName, _TRUNCATE);
    trimSpaces(trimmedDoctorName);
    capitalizeFirstLetter(trimmedDoctorName);

    displayPatientsOfDoctor(pTree->left, trimmedDoctorName);

    for (int i = 0; i < pTree->tpatient.nVisits; i++) {
        if (pTree->tpatient.visits[i]->doctor != NULL) {
            // Create a buffer to store the trimmed doctor's name from the visit
            char trimmedDoctorNameFromVisit[MAX_BUFFER_SIZE];

            // Copy and trim the doctor's name from the visit
            strncpy_s(trimmedDoctorNameFromVisit, sizeof(trimmedDoctorNameFromVisit), pTree->tpatient.visits[i]->doctor->name, _TRUNCATE);
            trimSpaces(trimmedDoctorNameFromVisit);

            if (strcmp(trimmedDoctorNameFromVisit, trimmedDoctorName) == 0) {
                printf("\n-------------------------\n");
                printf("Name: %s\n", pTree->tpatient.name);
                printf("ID: %s\n", pTree->tpatient.ID);
                printf("Arrival in : %d/%d/%d %d:%d\n",
                    pTree->tpatient.visits[i]->tArrival.year,
                    pTree->tpatient.visits[i]->tArrival.month,
                    pTree->tpatient.visits[i]->tArrival.day,
                    pTree->tpatient.visits[i]->tArrival.hour,
                    pTree->tpatient.visits[i]->tArrival.min);
                printf("\n-------------------------\n");

                // Set the flag to indicate a patient was displayed
                patientsDisplayed = 1;
                break; // Exit the loop once the patient is displayed
            }
        }
    }

    displayPatientsOfDoctor(pTree->right, trimmedDoctorName);

    // If this is the top-level call and no patients were displayed, print a message
    if (pTree->left == NULL && pTree->right == NULL && patientsDisplayed == 0) {
        printf("Doctor '%s' not found \n", trimmedDoctorName);
        patientsDisplayed = 0; // Reset for future calls
    }
}


// Function to discharge a patient
void dischargePatient(pInTree** pTree, pInLine** pLine, DocNode** pDoc, char ID[]) {
    // Search for the patient in the tree
    pInTree* patientNode = searchPatient(*pTree, ID);
    if (patientNode == NULL) {
        displayError(2); // Patient not found
        return;
    }

    // Remove the patient from the queue if present
    pInLine* temp = *pLine;
    pInLine* prev = NULL;

    // Traverse the queue to find the patient
    while (temp != NULL && strcmp(temp->lpatient->ID, ID) != 0) {
        prev = temp;
        temp = temp->next;
    }

    // If patient is found in the queue
    if (temp != NULL) {
        // If patient is the first in the queue
        if (prev == NULL) {
            *pLine = temp->next;
        }
        else {
            prev->next = temp->next;
        }
        freeMemory(temp);
    }

    // Update the visit information of the patient
    if (patientNode->tpatient.nVisits > 0) {
        struct Visit* lastVisit = patientNode->tpatient.visits[patientNode->tpatient.nVisits - 1];

        // Assuming the discharge date is the current date
        time_t t = time(NULL);
        struct tm tm;

        // Correctly call localtime_s
        errno_t err = localtime_s(&tm, &t);
        if (err != 0) {
            // Handle error
            printf("Error converting time\n");
            return;
        }

        lastVisit->tDismissed.year = tm.tm_year + 1900;
        lastVisit->tDismissed.month = tm.tm_mon + 1;
        lastVisit->tDismissed.day = tm.tm_mday;
        lastVisit->tDismissed.hour = tm.tm_hour;
        lastVisit->tDismissed.min = tm.tm_min;

        
        // Decrement the number of patients assigned to the doctor
        DocNode* doctorNode = *pDoc;

        while (doctorNode != NULL) {

            char temp1[MAX_BUFFER_SIZE];
            char temp2[MAX_BUFFER_SIZE];

            strcpy_s(temp1, sizeof(temp1), doctorNode->doctor.name);
            strcpy_s(temp2, sizeof(temp2), lastVisit->doctor->name);

            trimSpaces(temp1);
            trimSpaces(temp2);

            if (strcmp(temp1, temp2) == 0) {
                doctorNode->doctor.nPatients--;
                break;
            }
            doctorNode = doctorNode->next;
        }


       
        // Calculate the duration
        struct tm arrival = { 0 };
        arrival.tm_year = lastVisit->tArrival.year - 1900;
        arrival.tm_mon = lastVisit->tArrival.month - 1;
        arrival.tm_mday = lastVisit->tArrival.day;
        arrival.tm_hour = lastVisit->tArrival.hour;
        arrival.tm_min = lastVisit->tArrival.min;
        time_t arrivalTime = mktime(&arrival);

        struct tm dismissed = { 0 };
        dismissed.tm_year = lastVisit->tDismissed.year - 1900;
        dismissed.tm_mon = lastVisit->tDismissed.month - 1;
        dismissed.tm_mday = lastVisit->tDismissed.day;
        dismissed.tm_hour = lastVisit->tDismissed.hour;
        dismissed.tm_min = lastVisit->tDismissed.min;
        time_t dismissedTime = mktime(&dismissed);

        lastVisit->duration = difftime(dismissedTime, arrivalTime) / 3600.0; // Duration in hours
    }
    printf("\nPatient successfully discharged: ID = %s, Name = %s\n", patientNode->tpatient.ID, patientNode->tpatient.name);
    printf("Patients in queue: \n");
    displayPatientIDName(*pLine);
}

// Function to display patient IDs and names in the queue
void displayPatientIDName(pInLine* pLine) {
    if (pLine == NULL) {
        printf("Queue is empty.\n");
        return;
    }

    while (pLine != NULL) {
        Patient* patient = pLine->lpatient;

        // Print patient name and ID
        printf("\n-------------------------\n");
        printf("Name: %s\n", patient->name);
        printf("ID: %s\n", patient->ID);
        printf("\n-------------------------\n");

        pLine = pLine->next;
    }
}


// Function to check equality of two Date structures
int areDatesEqual(Date date1, Date date2) {
    return (date1.year == date2.year &&
        date1.month == date2.month &&
        date1.day == date2.day);
}

//validation
// Function to validate date input
int validateDate(int day, int month, int year) {
    if (year < 0 || month < 1 || month > 12 || day < 1 || day > 31) {
        return 0;
    }
    // Check for leap year
    if (month == 2) {
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
            return day <= 29;
        }
        else {
            return day <= 28;
        }
    }
    // Check for months with 30 days
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return day <= 30;
    }
    return 1;
}
// Function to remove a visit from a patient and print updated visits after removal
void removeVisit() {
    char ID[11];
    printf("Enter the patient's ID: ");
    scanf_s(" %10s", ID, (unsigned)_countof(ID));
    if (!validateInput(2, ID)) {
        displayError(1);
        return;
    }

    int day, month, year;

    pInTree* patientNode = searchPatient(pTree, ID);
    if (patientNode == NULL) {
        displayError(2);
        return;
    }

    if (patientNode->tpatient.nVisits == 1) {
        deletePatient(&pTree, ID);
        printf("Patient deleted: %s\n", ID);
    }
    else {
        int validDate = 0;
        while (!validDate) {
            printf("Enter the date of the visit to remove (DD MM YYYY): ");
            if (scanf_s("%d %d %d", &day, &month, &year) != 3) {
                // Clear invalid input
                while (getchar() != '\n');
                printf("Invalid input. Please enter numeric values for day, month, and year.\n");
                continue;
            }

            if (validateDate(day, month, year)) {
                validDate = 1;
            }
            else {
                printf("Invalid date. Please enter a valid date.\n");
            }
        }
        Date visitDate = { year, month, day, 0, 0 };
        // Find and remove the visit
        int visitFound = 0;
        for (int i = 0; i < patientNode->tpatient.nVisits; i++) {
            if (areDatesEqual(patientNode->tpatient.visits[i]->tArrival, visitDate)) {
                // Free memory associated with the visit
                freeMemory(patientNode->tpatient.visits[i]->vSummary);
                freeMemory(patientNode->tpatient.visits[i]);

                // Shift visits down
                for (int j = i; j < patientNode->tpatient.nVisits - 1; j++) {
                    patientNode->tpatient.visits[j] = patientNode->tpatient.visits[j + 1];
                }
                patientNode->tpatient.visits[patientNode->tpatient.nVisits - 1] = NULL; // Clear the last visit pointer
                patientNode->tpatient.nVisits--;

                visitFound = 1;
                printf("Visit removed for patient: %s\n", ID);
                break;
            }
        }
        if (!visitFound) {
            printf("No visit found for the specified date.\n");
            return;
        }
        // Print updated list of visits
        if (patientNode->tpatient.nVisits > 0) {
            printf("Updated visits for patient %s:\n", ID);
            for (int i = 0; i < patientNode->tpatient.nVisits; i++) {
                Visit* currentVisit = patientNode->tpatient.visits[i];
                if (currentVisit != NULL) {
                    printf("\nVisit %d:\n", i + 1);
                    printf("Arrival in ER: %d/%d/%d %d:%d\n",
                        currentVisit->tArrival.year,
                        currentVisit->tArrival.month,
                        currentVisit->tArrival.day,
                        currentVisit->tArrival.hour,
                        currentVisit->tArrival.min);
                    printf("Dismissed: %d/%d/%d %d:%d\n",
                        currentVisit->tDismissed.year,
                        currentVisit->tDismissed.month,
                        currentVisit->tDismissed.day,
                        currentVisit->tDismissed.hour,
                        currentVisit->tDismissed.min);
                    printf("Duration: %.2f hours\n", currentVisit->duration);
                    if (currentVisit->doctor != NULL) {
                        printf("Doctor: %s\n", currentVisit->doctor->name);
                    }
                    else {
                        printf("Doctor: Not assigned\n");
                    }
                    printf("Summary: %s\n", currentVisit->vSummary ? currentVisit->vSummary : "No summary available");
                }
            }
        }
        else {
            printf("No visit records found for this patient.\n");
        }
    }
}


// Function to free all patients in the BST
void freeAllPatients(pInTree* pTree) {
    if (pTree == NULL) {
        return;
    }
    freeAllPatients(pTree->left);
    freeAllPatients(pTree->right);
    for (int i = 0; i < pTree->tpatient.nVisits; i++) {
        freeMemory(pTree->tpatient.visits[i]->vSummary);
        freeMemory(pTree->tpatient.visits[i]);
    }
    freeMemory(pTree->tpatient.name);
    freeMemory(pTree);
}

// Function to free all patients in the queue
void freeAllPatientsInLine(pInLine* pLine) {
    if (pLine == NULL) {
        return;
    }
    freeAllPatientsInLine(pLine->next);
    freeMemory(pLine);
}

// Function to free all doctors in the linked list
void freeAllDoctors(DocNode* pDoc) {
    if (pDoc == NULL) {
        return;
    }
    freeAllDoctors(pDoc->next);
    freeMemory(pDoc);
}

// Function to close the hospital
void closeHospital() {

    freeAllPatients(pTree);
    freeAllPatientsInLine(pLine);
    freeAllDoctors(pDoc);
    clearFiles();
    printf("Thank you for using the Hospital Management System\n");
    printf("Hospital closed and data removed.\n");
}

void clearFiles() 
{

    FILE* file;

    file = fopen_s(&file, "Patients.txt", "w");
    file = fopen_s(&file, "Doctors.txt", "w");
    file = fopen_s(&file, "Line.txt", "w");
}

void exitProgram() {

    updateFiles(pTree, pLine, pDoc);
    freeAllPatients(pTree);
    freeAllPatientsInLine(pLine);
    freeAllDoctors(pDoc);

    printf("Thank you for using the Hospital Management System\n");
    printf("Good Bye!\n");
}

// Function to save data
void saveData() {
    updateFiles(pTree, pLine, pDoc);
    printf("Data saved.\n");
}

// Function to display the main menu
void displayMenu() {
    printf("1. Admit a new patient\n");
    printf("2. Check a patient's allergies\n");
    printf("3. Display all patients\n");
    printf("4. Display all admissions\n");
    printf("5. Display patients in line\n");
    printf("6. Advance a patient in line\n");
    printf("7. Display all doctors\n");
    printf("8. Display patients of a doctor\n");
    printf("9. Discharge a patient\n");
    printf("10. Remove a visit\n");
    printf("11. Remove a Patient\n");
    printf("12. Close the hospital\n");
    printf("13. Exit\n");
}

// Function to display the main menu
void mainMenu() {
    int choice;
    do 
    {
        displayMenu();
        printf("Enter your choice: ");
        scanf_s(" %d", &choice);
        printf("\n"); // Add space before action output
        switch (choice) {
            case 1:
                admitPatient(pDoc, &pTree, &pLine);
                printf("\n");
                break;
            case 2:
                checkPatientAllergies();
                printf("\n");
                break;
            case 3:
                displayAllPatients1();
                printf("\n");
                break;
            case 4:
                displayAllAdmissions();
                printf("\n");
                break;
            case 5:
                displayPatientsInLine();
                printf("\n");
                break;
            case 6:
                advancePatientInLine();
                printf("\n");
                break;
            case 7:
                displayAllDoctors1();
                printf("\n");
                break;
            case 8: {
                char doctorName[MAX_BUFFER_SIZE];
                printf("Enter the doctor's name: ");
                scanf_s(" %[^\n]", doctorName, (unsigned)_countof(doctorName));
                displayPatientsOfDoctor(pTree, doctorName);
                printf("\n");
                break;
            }
            case 9:
            {
                char ID[11];

                int valid = 0;

                //validation for the patient's ID.
                while (!valid) {
                    printf("Enter the patient's ID: ");
                    scanf_s(" %10s", ID, (unsigned)_countof(ID));

                    //checking the correct length of the ID.
                    if (isValidID(ID)) {
                        valid = 1;
                    }
                    else {
                        printf("Invalid ID. Please enter a 9-digit numeric ID.\n");
                    }
                }
                dischargePatient(&pTree,&pLine,&pDoc,ID);
                printf("\n");
                break;
            }
            case 10:
                removeVisit();
                printf("\n");
                break;
            case 11:
            {             
                removePatientOption();
                printf("\n");
                break;
            }
            case 12:
                closeHospital();
                exit(0);
                break;
            case 13:
                exitProgram();
                exit(0);
                break;
            default:
                displayError(1);
                break;

                printf("\n"); // Add space after action output
        }
    } while (choice != 15);

}

// Function to initialize the emergency room
void initEmergencyRoom() {
    loadPatients(&pTree);
    loadDoctors(&pDoc);
    loadLine(&pLine);
    mainMenu();
}

//Helper function to trim spaces
void trimSpaces(char* str) {
    char* end;
    char* start;

    // Trim leading space by finding the first non-space character
    start = str;
    while (isspace((unsigned char)*start)) start++;

    if (*start == 0) { // All spaces?
        *str = 0;
        return;
    }

    // Move trimmed string to the beginning
    memmove(str, start, strlen(start) + 1);

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Write new null terminator
    *(end + 1) = 0;
}

// Function to display a concise list of patients (ID and Name)
void displayPatientList(pInTree* pTree) {
    if (pTree == NULL) {
        return;
    }
    displayPatientList(pTree->left);
    printf("ID: %s, Name: %s\n", pTree->tpatient.ID, pTree->tpatient.name);
    displayPatientList(pTree->right);
}

// Function to display visits in reverse chronological order
void displayVisitsInReverse(Visit* visits[], int nVisits) {
    for (int i = nVisits - 1; i >= 0; i--) {
        printf("\nVisit %d:\n", nVisits - i);
        printf("Arrival: %d/%d/%d %d:%d\n", visits[i]->tArrival.year, visits[i]->tArrival.month, visits[i]->tArrival.day, visits[i]->tArrival.hour, visits[i]->tArrival.min);
        if (visits[i]->tDismissed.year != -1) {
            printf("Dismissed: %d/%d/%d %d:%d\n", visits[i]->tDismissed.year, visits[i]->tDismissed.month, visits[i]->tDismissed.day, visits[i]->tDismissed.hour, visits[i]->tDismissed.min);
        }
        printf("Duration: %.2f hours\n", visits[i]->duration);
        printf("Doctor: %s\n", visits[i]->doctor->name);
        printf("Summary: %s\n", visits[i]->vSummary);
        printf("\n");
    }
}

int isValidID(char* id) {
    // Check if the length is exactly 9
    if (strlen(id) != 9) {
        return 0;
    }
    // Check if all characters are digits
    for (int i = 0; i < 9; i++) {
        if (!isdigit(id[i])) {
            return 0;
        }
    }
    return 1;
}


