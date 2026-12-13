#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME 50
#define MAX_COURSE 30
#define PASSING_GRADE 75.0

int    ids[MAX_STUDENTS];
char   names[MAX_STUDENTS][MAX_NAME];
int    ages[MAX_STUDENTS];
char   courses[MAX_STUDENTS][MAX_COURSE];
int    present[MAX_STUDENTS];   
int    totalDays[MAX_STUDENTS]; 
int    count = 0;              

void clearBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int findStudent(int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (ids[i] == id) return i;
    }
    return -1;
}

void displayMenu(void) {
    printf("\n================================\n");
    printf("      STUDENT RECORD SYSTEM\n");
    printf("================================\n");
    printf("1. Add Student\n");
    printf("2. View Students\n");
    printf("3. Search Student\n");
    printf("4. Grade Calculator\n");
    printf("5. Attendance Checker\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}

void addStudent(void) {
    int id;
    if (count >= MAX_STUDENTS) {
        printf("Record is full!\n");
        return;
    }
    printf("\nEnter Student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        clearBuffer();
        return;
    }
    if (findStudent(id) != -1) {
        printf("Student ID already exists!\n");
        clearBuffer();
        return;
    }
    ids[count] = id;
    clearBuffer();

    printf("Enter Name: ");
    fgets(names[count], MAX_NAME, stdin);
    names[count][strcspn(names[count], "\n")] = '\0';

    printf("Enter Age: ");
    while (scanf("%d", &ages[count]) != 1 || ages[count] <= 0) {
        printf("Invalid age. Try again: ");
        clearBuffer();
    }
    clearBuffer();

    printf("Enter Course: ");
    fgets(courses[count], MAX_COURSE, stdin);
    courses[count][strcspn(courses[count], "\n")] = '\0';

    present[count] = 0;
    totalDays[count] = 0;
    count++;
    printf("\nStudent successfully added!\n");
}

void viewStudents(void) {
    int i;
    if (count == 0) {
        printf("\nNo students recorded yet.\n");
        return;
    }
    printf("\n%-8s %-25s %-5s %-10s\n", "ID", "Name", "Age", "Course");
    printf("------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-8d %-25s %-5d %-10s\n",
               ids[i], names[i], ages[i], courses[i]);
    }
}

void searchStudent(void) {
    int id, idx;
    printf("\nEnter Student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        clearBuffer();
        return;
    }
    clearBuffer();
    idx = findStudent(id);
    if (idx == -1) {
        printf("Student not found.\n");
    } else {
        printf("\nStudent Found!\n");
        printf("Name: %s\n", names[idx]);
        printf("Age: %d\n", ages[idx]);
        printf("Course: %s\n", courses[idx]);
    }
}

void gradeCalculator(void) {
    double prelim, midterm, final, avg;
    printf("\nEnter Prelim Grade: ");
    if (scanf("%lf", &prelim) != 1) { clearBuffer(); printf("Invalid input!\n"); return; }
    printf("Enter Midterm Grade: ");
    if (scanf("%lf", &midterm) != 1) { clearBuffer(); printf("Invalid input!\n"); return; }
    printf("Enter Final Grade: ");
    if (scanf("%lf", &final) != 1) { clearBuffer(); printf("Invalid input!\n"); return; }
    clearBuffer();

    if (prelim < 0 || prelim > 100 || midterm < 0 || midterm > 100 ||
        final < 0 || final > 100) {
        printf("Grades must be between 0 and 100.\n");
        return;
    }
    avg = (prelim + midterm + final) / 3.0;
    printf("\nAverage: %.2f\n", avg);
    if (avg >= PASSING_GRADE)
        printf("Status: PASSED\n");
    else
        printf("Status: FAILED\n");
}

void attendanceChecker(void) {
    int id, idx, days, daysPresent;
    double pct;
    printf("\nEnter Student ID: ");
    if (scanf("%d", &id) != 1) { clearBuffer(); printf("Invalid ID!\n"); return; }
    clearBuffer();
    idx = findStudent(id);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }
    printf("Student: %s\n", names[idx]);
    printf("Enter total class days: ");
    if (scanf("%d", &days) != 1 || days <= 0) { clearBuffer(); printf("Invalid input!\n"); return; }
    printf("Enter days present: ");
    if (scanf("%d", &daysPresent) != 1 || daysPresent < 0 || daysPresent > days) {
        clearBuffer();
        printf("Invalid input!\n");
        return;
    }
    clearBuffer();
    totalDays[idx] = days;
    present[idx] = daysPresent;
    pct = (double)daysPresent / days * 100.0;
    printf("\nAttendance: %.2f%%\n", pct);
    if (pct >= 80.0)
        printf("Status: GOOD ATTENDANCE\n");
    else
        printf("Status: POOR ATTENDANCE (below 80%%)\n");
}

int main(void) {
    int choice;
    do {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            choice = 0;
        } else {
            clearBuffer();
        }
        switch (choice) {
            case 1: addStudent();        break;
            case 2: viewStudents();      break;
            case 3: searchStudent();     break;
            case 4: gradeCalculator();   break;
            case 5: attendanceChecker(); break;
            case 6: printf("\nThank you! Goodbye.\n"); break;
            default: printf("\nInvalid choice! Please enter 1-6.\n");
        }
    } while (choice != 6);
    return 0;
}
