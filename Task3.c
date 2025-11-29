#include <stdio.h>
#include <string.h>

struct Employee {
    int employeeId;
    char employeeName[100];
    char employeeDesignation[100];
    int employeeSalary;
};

void displayEmployees(struct Employee employees[], int totalEmployees) {
    int i;
    printf("-------------------------------------------------------------\n");
    printf("ID\tName\t\tDesignation\t\tSalary\n");
    printf("-------------------------------------------------------------\n");
    for (i = 0; i < totalEmployees; i++) {
        printf("%d\t%s\t\t%s\t\t%d\n", employees[i].employeeId, employees[i].employeeName, employees[i].employeeDesignation, employees[i].employeeSalary);
    }
    printf("-------------------------------------------------------------\n");
}

void findHighestSalary(struct Employee employees[], int totalEmployees) {
    int i;
    int highestIndex = 0;
    for (i = 1; i < totalEmployees; i++) {
        if (employees[i].employeeSalary > employees[highestIndex].employeeSalary) {
            highestIndex = i;
        }
    }
    printf("Employee With Highest Salary:\n");
    printf("ID: %d\n", employees[highestIndex].employeeId);
    printf("Name: %s\n", employees[highestIndex].employeeName);
    printf("Designation: %s\n", employees[highestIndex].employeeDesignation);
    printf("Salary: %d\n", employees[highestIndex].employeeSalary);
}

void searchEmployee(struct Employee employees[], int totalEmployees) {
    int choice;
    int searchId;
    char searchName[100];
    int i;
    int found = 0;

    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter ID to search: ");
        scanf("%d", &searchId);
        for (i = 0; i < totalEmployees; i++) {
            if (employees[i].employeeId == searchId) {
                printf("ID: %d\n", employees[i].employeeId);
                printf("Name: %s\n", employees[i].employeeName);
                printf("Designation: %s\n", employees[i].employeeDesignation);
                printf("Salary: %d\n", employees[i].employeeSalary);
                found = 1;
                break;
            }
        }
        if (found == 0) {
            printf("Employee not found\n");
        }
    }

    if (choice == 2) {
        printf("Enter Name to search: ");
        scanf("%s", searchName);
        for (i = 0; i < totalEmployees; i++) {
            if (strcmp(employees[i].employeeName, searchName) == 0) {
                printf("ID: %d\n", employees[i].employeeId);
                printf("Name: %s\n", employees[i].employeeName);
                printf("Designation: %s\n", employees[i].employeeDesignation);
                printf("Salary: %d\n", employees[i].employeeSalary);
                found = 1;
                break;
            }
        }
        if (found == 0) {
            printf("Employee not found\n");
        }
    }
}

int main() {
    int totalEmployees;
    int i;
    int menuChoice;

    printf("Enter number of employees: ");
    scanf("%d", &totalEmployees);

    struct Employee employees[totalEmployees];

    for (i = 0; i < totalEmployees; i++) {
        printf("Enter Employee ID: ");
        scanf("%d", &employees[i].employeeId);

        printf("Enter Employee Name: ");
        scanf("%s", employees[i].employeeName);

        printf("Enter Employee Designation: ");
        scanf("%s", employees[i].employeeDesignation);

        printf("Enter Employee Salary: ");
        scanf("%d", &employees[i].employeeSalary);
    }

    while (1) {
        printf("\nMenu:\n");
        printf("1. Display All Employees\n");
        printf("2. Find Employee With Highest Salary\n");
        printf("3. Search Employee\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &menuChoice);

        if (menuChoice == 1) {
            displayEmployees(employees, totalEmployees);
        }

        if (menuChoice == 2) {
            findHighestSalary(employees, totalEmployees);
        }

        if (menuChoice == 3) {
            searchEmployee(employees, totalEmployees);
        }

        if (menuChoice == 4) {
            break;
        }
    }

    return 0;
}
