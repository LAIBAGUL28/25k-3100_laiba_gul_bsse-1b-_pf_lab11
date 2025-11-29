#include <stdio.h>
#include <string.h>
//pf lab 11 q3
struct Employee {
    int empID;
    char name[100];
    char department[20];   // IT, HR, Finance, Marketing, Operations
    char designation[20];  // Intern, Junior, Senior, Manager, Director
    double salary;
    int joinDay;
    int joinMonth;
    int joinYear;
    char phone[15];
    char email[50];
};

// Function of how much year  experience
int calculateExperience(struct Employee emp, int currentYear) {
    return currentYear - emp.joinYear;
}

// Function to display employee info
void displayEmployee(struct Employee emp, int currentYear) {
    int experience = calculateExperience(emp, currentYear);
    printf("\nEmployee ID: %d\n", emp.empID);
    printf("Name: %s\n", emp.name);
    printf("Department: %s\n", emp.department);
    printf("Designation: %s\n", emp.designation);
    printf("Salary: $%.2lf\n", emp.salary);
    printf("Date of Joining: %02d-%02d-%04d\n", emp.joinDay, emp.joinMonth, emp.joinYear);
    printf("Years of Experience: %d\n", experience);
    printf("Phone: %s\n", emp.phone);
    printf("Email: %s\n", emp.email);
}

// Function 
void giveAppraisal(struct Employee *emp, int performance) {
    double increment = 0;
    if(performance == 1) increment = 0.05;
    else if(performance == 2) increment = 0.10;
    else if(performance == 3) increment = 0.15;
    emp->salary += emp->salary * increment;
}

// Function to check promotion eligibility (>3 years in current role)
int eligibleForPromotion(struct Employee emp, int currentYear) {
    int experience = calculateExperience(emp, currentYear);
    return experience > 3;
}

// Department-wise salary statistics
void departmentSalaryStats(struct Employee emp[], int n, char dept[], int currentYear) {
    int i;
    int count = 0;
    double totalSalary = 0;
    for(i=0; i<n; i++) {
        if(strcmp(emp[i].department, dept) == 0) {
            totalSalary += emp[i].salary;
            count++;
        }
    }
    if(count == 0) {
        printf("No employees in department %s\n", dept);
        return;
    }
    printf("\nDepartment: %s\n", dept);
    printf("Total Employees: %d\n", count);
    printf("Total Salary: $%.2lf\n", totalSalary);
    printf("Average Salary: $%.2lf\n", totalSalary/count);
}

int main() {
    struct Employee emp[50]; // Maximum 50 employees
    int empCount = 0;
    int choice;
    int currentYear;
    int i;
    int id;
    int perf;
    int minExp;
    char dept[20];
    char desig[20];

    printf("Enter current year: ");
    scanf("%d", &currentYear);

    do {
        printf("\n--- Employee Record System ---\n");
        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Department-wise Salary Stats\n");
        printf("4. Annual Appraisal\n");
        printf("5. Search by Department\n");
        printf("6. Search by Designation\n");
        printf("7. Search by Experience\n");
        printf("8. Display Promotion Eligible Employees\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                empCount++;
                emp[empCount-1].empID = empCount;
                printf("Enter name: ");
                scanf(" %[^\n]s", emp[empCount-1].name);
                printf("Enter department (IT/HR/Finance/Marketing/Operations): ");
                scanf("%s", emp[empCount-1].department);
                printf("Enter designation (Intern/Junior/Senior/Manager/Director): ");
                scanf("%s", emp[empCount-1].designation);
                printf("Enter salary: $");
                scanf("%lf", &emp[empCount-1].salary);
                printf("Enter joining date (DD MM YYYY): ");
                scanf("%d %d %d", &emp[empCount-1].joinDay, &emp[empCount-1].joinMonth, &emp[empCount-1].joinYear);
                printf("Enter phone number: ");
                scanf("%s", emp[empCount-1].phone);
                printf("Enter email: ");
                scanf("%s", emp[empCount-1].email);
                printf("Employee added successfully!\n");
                break;

            case 2:
                for(i=0;i<empCount;i++) {
                    displayEmployee(emp[i], currentYear);
                }
                break;

            case 3:
                printf("Enter department for salary stats: ");
                scanf("%s", dept);
                departmentSalaryStats(emp, empCount, dept, currentYear);
                break;

            case 4:
                printf("Enter Employee ID for appraisal: ");
                scanf("%d", &id);
                if(id <=0 || id > empCount) { printf("Invalid Employee ID!\n"); break; }
                printf("Enter performance (1=Poor, 2=Average, 3=Excellent): ");
                scanf("%d", &perf);
                giveAppraisal(&emp[id-1], perf);
                printf("Appraisal applied. New Salary: $%.2lf\n", emp[id-1].salary);
                break;

            case 5:
                printf("Enter department to search: ");
                scanf("%s", dept);
                for(i=0;i<empCount;i++) {
                    if(strcmp(emp[i].department, dept) == 0) {
                        displayEmployee(emp[i], currentYear);
                    }
                }
                break;

            case 6:
                printf("Enter designation to search: ");
                scanf("%s", desig);
                for(i=0;i<empCount;i++) {
                    if(strcmp(emp[i].designation, desig) == 0) {
                        displayEmployee(emp[i], currentYear);
                    }
                }
                break;

            case 7:
                printf("Enter minimum years of experience to search: ");
                scanf("%d", &minExp);
                for(i=0;i<empCount;i++) {
                    if(calculateExperience(emp[i], currentYear) >= minExp) {
                        displayEmployee(emp[i], currentYear);
                    }
                }
                break;

            case 8:
                printf("\nEmployees eligible for promotion (>3 years in current role):\n");
                for(i=0;i<empCount;i++) {
                    if(eligibleForPromotion(emp[i], currentYear)) {
                        displayEmployee(emp[i], currentYear);
                    }
                }
                break;

            case 0:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 0);

    return 0;
}

