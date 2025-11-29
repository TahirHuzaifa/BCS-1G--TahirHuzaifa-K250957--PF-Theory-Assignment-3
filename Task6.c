#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int studentID;
    char fullName[100];
    char batchName[50];
    char membershipType[20];
    char registrationDate[20];
    char dateOfBirth[20];
    char interestIn[20];
};

struct Student *allStudents = NULL;
int totalStudents = 0;
int totalCapacity = 0;

void readLine(char *array, int size) {
    fgets(array, size, stdin);
    array[strcspn(array, "\n")] = '\0';
}

void loadDatabase(const char *fileName) {
    FILE *filePointer = fopen(fileName, "rb");
    if (filePointer == NULL) {
        return;
    }

    fseek(filePointer, 0, SEEK_END);
    long fileSize = ftell(filePointer);
    rewind(filePointer);

    if (fileSize <= 0) {
        fclose(filePointer);
        return;
    }

    int recordCount = fileSize / sizeof(struct Student);

    totalCapacity = recordCount;
    totalStudents = recordCount;

    allStudents = malloc(totalCapacity * sizeof(struct Student));
    if (allStudents == NULL) {
        printf("memory error\n");
        fclose(filePointer);
        exit(1);
    }

    fread(allStudents, sizeof(struct Student), recordCount, filePointer);
    fclose(filePointer);
}

void saveDatabase(const char *fileName) {
    FILE *filePointer = fopen(fileName, "wb");
    if (filePointer == NULL) {
        printf("file error\n");
        return;
    }

    fwrite(allStudents, sizeof(struct Student), totalStudents, filePointer);
    fclose(filePointer);
}

int findStudentIndex(int id) {
    for (int i = 0; i < totalStudents; i++) {
        if (allStudents[i].studentID == id) {
            return i;
        }
    }
    return -1;
}

void addStudent() {
    int newID;
    scanf("%d", &newID);
    getchar();

    if (findStudentIndex(newID) != -1) {
        printf("duplicate id\n");
        return;
    }

    if (totalStudents == totalCapacity) {
        int newCapacity = totalCapacity == 0 ? 10 : totalCapacity * 2;
        struct Student *temp = realloc(allStudents, newCapacity * sizeof(struct Student));
        if (temp == NULL) {
            printf("memory error\n");
            return;
        }
        allStudents = temp;
        totalCapacity = newCapacity;
    }

    struct Student newStudent;
    newStudent.studentID = newID;

    readLine(newStudent.fullName, 100);
    readLine(newStudent.batchName, 50);
    readLine(newStudent.membershipType, 20);
    readLine(newStudent.registrationDate, 20);
    readLine(newStudent.dateOfBirth, 20);
    readLine(newStudent.interestIn, 20);

    allStudents[totalStudents] = newStudent;
    totalStudents = totalStudents + 1;

    saveDatabase("members.dat");
}

void updateStudent() {
    int updateID;
    scanf("%d", &updateID);
    getchar();

    int index = findStudentIndex(updateID);
    if (index == -1) {
        printf("not found\n");
        return;
    }

    readLine(allStudents[index].batchName, 50);
    readLine(allStudents[index].membershipType, 20);

    saveDatabase("members.dat");
}

void deleteStudent() {
    int deleteID;
    scanf("%d", &deleteID);
    getchar();

    int index = findStudentIndex(deleteID);
    if (index == -1) {
        printf("not found\n");
        return;
    }

    for (int i = index; i < totalStudents - 1; i++) {
        allStudents[i] = allStudents[i + 1];
    }

    totalStudents = totalStudents - 1;

    saveDatabase("members.dat");
}

void viewAll() {
    for (int i = 0; i < totalStudents; i++) {
        printf("%d %s %s %s %s %s %s\n",
               allStudents[i].studentID,
               allStudents[i].fullName,
               allStudents[i].batchName,
               allStudents[i].membershipType,
               allStudents[i].registrationDate,
               allStudents[i].dateOfBirth,
               allStudents[i].interestIn);
    }
}

void batchReport() {
    char batchSearch[50];
    char interestSearch[20];

    readLine(batchSearch, 50);
    readLine(interestSearch, 20);

    for (int i = 0; i < totalStudents; i++) {
        if (strcmp(allStudents[i].batchName, batchSearch) == 0 &&
            strcmp(allStudents[i].interestIn, interestSearch) == 0) {

            printf("%d %s %s %s %s %s %s\n",
                   allStudents[i].studentID,
                   allStudents[i].fullName,
                   allStudents[i].batchName,
                   allStudents[i].membershipType,
                   allStudents[i].registrationDate,
                   allStudents[i].dateOfBirth,
                   allStudents[i].interestIn);
        }
    }
}

void showMenu() {
    printf("1 Register New Student\n");
    printf("2 Update Student Information\n");
    printf("3 Delete Student\n");
    printf("4 View All Students\n");
    printf("5 Generate Batch Report\n");
    printf("6 Exit Program\n");
}

void saveTextFile(const char *fileName) {
    FILE *filePointer = fopen(fileName, "w");
    if (filePointer == NULL) {
        printf("file error\n");
        return;
    }

    for (int i = 0; i < totalStudents; i++) {
        fprintf(filePointer, "%d %s %s %s %s %s %s\n",
            allStudents[i].studentID,
            allStudents[i].fullName,
            allStudents[i].batchName,
            allStudents[i].membershipType,
            allStudents[i].registrationDate,
            allStudents[i].dateOfBirth,
            allStudents[i].interestIn);
    }

    fclose(filePointer);
}


int main() {
    loadDatabase("members.dat");

    while (1) {
        showMenu();
        int choice;
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            addStudent();
        }

        if (choice == 2) {
            updateStudent();
        }

        if (choice == 3) {
            deleteStudent();
        }

        if (choice == 4) {
            viewAll();
        }

        if (choice == 5) {
            batchReport();
        }

        if (choice == 6) {
        saveDatabase("members.dat");
        saveTextFile("students.txt");
        break;
        }

    }

    return 0;
}
