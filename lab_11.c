#include <stdio.h>
#include <string.h>
//pf lab 11 q1
struct student {
    char name[100];
    int roll;
    int m1, m2, m3;
    float avg;
    char grade[3];   
};

// Function 
void Grade(float avg, char grade[]) {
    if (avg >= 90 && avg <= 100) strcpy(grade, "A+");
    else if (avg >= 80) strcpy(grade, "A");
    else if (avg >= 70) strcpy(grade, "B+");
    else if (avg >= 60) strcpy(grade, "B");
    else if (avg >= 50) strcpy(grade, "C");
    else strcpy(grade, "F");
}

// Function 
int validMark(int m) {
    return (m >= 0 && m <= 100);
}

int main() {
    int n, i, j, r, found;
    char g[3], searchName[100];

    printf("Enter number of students: ");
    scanf("%d", &n);

    struct student s[n];

    // INPUT
    for (i = 0; i < n; i++) {
        printf("\nEnter name of student %d: ", i + 1);
        scanf(" %[^\n]s", s[i].name);  // Read full name with spaces

        printf("Enter roll number: ");
        scanf("%d", &s[i].roll);

        // Input MARKS
        do {
            printf("Enter marks in Subject 1 (0-100): ");
            scanf("%d", &s[i].m1);
        } while (!validMark(s[i].m1));

        do {
            printf("Enter marks in Subject 2 (0-100): ");
            scanf("%d", &s[i].m2);
        } while (!validMark(s[i].m2));

        do {
            printf("Enter marks in Subject 3 (0-100): ");
            scanf("%d", &s[i].m3);
        } while (!validMark(s[i].m3));

        // Calculate percentage
        s[i].avg = (s[i].m1 + s[i].m2 + s[i].m3) / 3.0;

        // Assign grade
        Grade(s[i].avg, s[i].grade);
    }

    // CLASS AVERAGE
    float classAvg = 0;
    for (i = 0; i < n; i++) {
        classAvg += s[i].avg;
    }
    classAvg /= n;
    printf("\nClass Average: %.2f\n", classAvg);

    // DISPLAY ABOVE AVERAGE STUDENTS
    printf("\nStudents ABOVE AVERAGE:\n");
    for (i = 0; i < n; i++) {
        if (s[i].avg > classAvg) {
            printf("%s (%.2f)\n", s[i].name, s[i].avg);
        }
    }

    // DISPLAY BELOW AVERAGE STUDENTS
    printf("\nStudents BELOW AVERAGE:\n");
    for (i = 0; i < n; i++) {
        if (s[i].avg < classAvg) {
            printf("%s (%.2f)\n", s[i].name, s[i].avg);
        }
    }

    // FIND STUDENT BY GRADE
    printf("\nEnter grade to search (A+, A, B+, B, C, F): ");
    scanf("%s", g);

    printf("\nStudents with grade %s:\n", g);
    found = 0;
    for (i = 0; i < n; i++) {
        if (strcmp(s[i].grade, g) == 0) {
            printf("%s  Roll: %d  Avg: %.2f\n", s[i].name, s[i].roll, s[i].avg);
            found = 1;
        }
    }
    if (!found) printf("No students with grade %s found.\n", g);

    // SEARCH BY ROLL
    printf("\nEnter roll number to search: ");
    scanf("%d", &r);

    found = 0;
    for (i = 0; i < n; i++) {
        if (s[i].roll == r) {
            printf("Found: %s  Avg: %.2f  Grade: %s\n", s[i].name, s[i].avg, s[i].grade);
            found = 1;
            break;
        }
    }
    if (!found) printf("No student found with roll %d.\n", r);

    // SEARCH BY NAME
    printf("\nEnter name to search: ");
    scanf(" %[^\n]s", searchName);

    found = 0;
    for (i = 0; i < n; i++) {
        if (strcmp(s[i].name, searchName) == 0) {
            printf("Found: Roll %d  Avg %.2f  Grade %s\n", s[i].roll, s[i].avg, s[i].grade);
            found = 1;
            break;
        }
    }
    if (!found) printf("No student found with name %s.\n", searchName);

    // RANKING 
    printf("\nSTUDENT RANKING (Highest to Lowest):\n");
    struct student temp;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (s[j].avg > s[i].avg) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    for (i = 0; i < n; i++) {
        printf("Rank %d: %s  (%.2f - %s)\n", i + 1, s[i].name, s[i].avg, s[i].grade);
    }

    return 0;
}

