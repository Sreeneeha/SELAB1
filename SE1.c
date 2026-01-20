#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100
#define SUBJECTS 5

typedef struct {
    char id[20];
    char name[50];
    int marks[SUBJECTS];
    int total;
    float percentage;
    char grade[3];
} Student;

int isValidID(char id[], Student s[], int n) {
    for (int i = 0; id[i]; i++) {
        if (!isalnum(id[i]))
            return 0;
    }
    for (int i = 0; i < n; i++) {
        if (strcmp(id, s[i].id) == 0)
            return 0;
    }
    return 1;
}

int isValidName(char name[]) {
    for (int i = 0; name[i]; i++) {
        if (!isalpha(name[i]) && name[i] != ' ')
            return 0;
    }
    return 1;
}

int isValidMarks(int m) {
    return (m >= 0 && m <= 100);
}

void computeResult(Student *s) {
    s->total = 0;
    for (int i = 0; i < SUBJECTS; i++)
        s->total += s->marks[i];
    s->percentage = s->total / (float)SUBJECTS;
}

void assignGrade(Student *s) {
    float p = s->percentage;

    if (p >= 90) strcpy(s->grade, "O");
    else if (p >= 85) strcpy(s->grade, "A+");
    else if (p >= 75) strcpy(s->grade, "A");
    else if (p >= 65) strcpy(s->grade, "B+");
    else if (p >= 60) strcpy(s->grade, "B");
    else if (p >= 55) strcpy(s->grade, "C");
    else if (p >= 50) strcpy(s->grade, "D");
    else strcpy(s->grade, "F");
}

void inputStudents(Student s[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Student %d\n", i + 1);

        do {
            printf("Student ID: ");
            scanf("%s", s[i].id);
            if (!isValidID(s[i].id, s, i))
                printf("Invalid or Duplicate ID. Try again.\n");
        } while (!isValidID(s[i].id, s, i));

        getchar();

        do {
            printf("Name: ");
            fgets(s[i].name, sizeof(s[i].name), stdin);
            s[i].name[strcspn(s[i].name, "\n")] = '\0';
            if (!isValidName(s[i].name))
                printf("Invalid Name. Only alphabets allowed.\n");
        } while (!isValidName(s[i].name));

        for (int j = 0; j < SUBJECTS; j++) {
            do {
                printf("Marks in Subject %d: ", j + 1);
                scanf("%d", &s[i].marks[j]);
                if (!isValidMarks(s[i].marks[j]))
                    printf("Marks must be between 0 and 100.\n");
            } while (!isValidMarks(s[i].marks[j]));
        }

        computeResult(&s[i]);
        assignGrade(&s[i]);
    }
}

void displayStudents(Student s[], int n) {
    printf("\n---------------------------------------------------------------------------------\n");
    printf("ID\t\tName\t\tMarks(5)\t\tTotal\tPercent\tGrade\n");
    printf("---------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%s\t%s\t", s[i].id, s[i].name);
        for (int j = 0; j < SUBJECTS; j++)
            printf("%d ", s[i].marks[j]);
        printf("\t%d\t%.2f\t%s\n", s[i].total, s[i].percentage, s[i].grade);
    }
}

void classStatistics(Student s[], int n) {
    float sum = 0, highest = s[0].percentage, lowest = s[0].percentage;
    int gradeCount[8] = {0};

    for (int i = 0; i < n; i++) {
        sum += s[i].percentage;
        if (s[i].percentage > highest) highest = s[i].percentage;
        if (s[i].percentage < lowest) lowest = s[i].percentage;

        if (strcmp(s[i].grade, "O") == 0) gradeCount[0]++;
        else if (strcmp(s[i].grade, "A+") == 0) gradeCount[1]++;
        else if (strcmp(s[i].grade, "A") == 0) gradeCount[2]++;
        else if (strcmp(s[i].grade, "B+") == 0) gradeCount[3]++;
        else if (strcmp(s[i].grade, "B") == 0) gradeCount[4]++;
        else if (strcmp(s[i].grade, "C") == 0) gradeCount[5]++;
        else if (strcmp(s[i].grade, "D") == 0) gradeCount[6]++;
        else gradeCount[7]++;
    }

    printf("\nClass Average Percentage: %.2f", sum / n);
    printf("\nHighest Percentage: %.2f", highest);
    printf("\nLowest Percentage: %.2f", lowest);

    printf("\n\nGrade Distribution:");
    printf("\nO  : %d", gradeCount[0]);
    printf("\nA+ : %d", gradeCount[1]);
    printf("\nA  : %d", gradeCount[2]);
    printf("\nB+ : %d", gradeCount[3]);
    printf("\nB  : %d", gradeCount[4]);
    printf("\nC  : %d", gradeCount[5]);
    printf("\nD  : %d", gradeCount[6]);
    printf("\nF  : %d", gradeCount[7]);
}

int main() {
    Student students[MAX];
    int n;

    printf("Enter number of students: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of students.\n");
        return 1;
    }

    inputStudents(students, n);
    displayStudents(students, n);
    classStatistics(students, n);

    return 0;
}
