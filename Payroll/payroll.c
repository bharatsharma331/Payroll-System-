#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float hours_worked;
    float hourly_rate;
    float gross_pay;
    float deductions;
    float net_pay;
} Employee;

// Function declarations
void addEmployee();
void viewEmployees();
void searchEmployeeById();
void menu();

int main() {
    menu();
    return 0;
}

void menu() {
    int choice;
    while (1) {
        printf("\nPayroll Management System\n");
        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Search by ID\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                addEmployee();
                break;
            case 2:
                viewEmployees();
                break;
            case 3:
                searchEmployeeById();
                break;
            case 4:
                printf("Exiting...\n");
                return;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

void addEmployee() {
    FILE *fp;
    Employee emp;
    printf("\nEnter Employee ID: ");
    scanf("%d", &emp.id);
    printf("Enter Name: ");
    scanf("%s", emp.name);
    printf("Enter Hours Worked: ");
    scanf("%f", &emp.hours_worked);
    printf("Enter Hourly Rate: ");
    scanf("%f", &emp.hourly_rate);

    emp.gross_pay = emp.hours_worked * emp.hourly_rate;
    emp.deductions = emp.gross_pay * 0.10;
    emp.net_pay = emp.gross_pay - emp.deductions;

    fp = fopen("employees.dat", "ab");
    if(fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fwrite(&emp, sizeof(Employee), 1, fp);
    fclose(fp);

    printf("Employee added successfully!\n");
}

void viewEmployees() {
    FILE *fp;
    Employee emp;
    int found = 0;

    fp = fopen("employees.dat", "rb");
    if(fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n%-5s %-15s %-10s %-10s %-10s %-10s %-10s\n",
        "ID", "Name", "Hours", "Rate", "Gross", "Deduct", "Net");
    printf("-------------------------------------------------------------\n");

    while(fread(&emp, sizeof(Employee), 1, fp) == 1) {
        printf("%-5d %-15s %-10.2f %-10.2f %-10.2f %-10.2f %-10.2f\n",
            emp.id, emp.name, emp.hours_worked, emp.hourly_rate,
            emp.gross_pay, emp.deductions, emp.net_pay);
        found = 1;
    }
    fclose(fp);

    if (!found) {
        printf("No employee records!\n");
    }
}

void searchEmployeeById() {
    FILE *fp;
    Employee emp;
    int targetId, found = 0;

    printf("Enter Employee ID to search: ");
    scanf("%d", &targetId);

    fp = fopen("employees.dat", "rb");
    if(fp == NULL) {
        printf("No records found.\n");
        return;
    }

    while(fread(&emp, sizeof(Employee), 1, fp) == 1) {
        if(emp.id == targetId) {
            printf("\nRecord Found:\n");
            printf("ID: %d\n", emp.id);
            printf("Name: %s\n", emp.name);
            printf("Hours Worked: %.2f\n", emp.hours_worked);
            printf("Hourly Rate: %.2f\n", emp.hourly_rate);
            printf("Gross Pay: %.2f\n", emp.gross_pay);
            printf("Deductions: %.2f\n", emp.deductions);
            printf("Net Pay: %.2f\n", emp.net_pay);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found) {
        printf("Employee with ID %d not found!\n", targetId);
    }
}
