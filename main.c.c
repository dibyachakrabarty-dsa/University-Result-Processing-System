#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    char name[50];
    int roll;
    char dept[10];
    int subjects;
    char subjectName[10][30];
    float marks[10];
    float credits[10];
    float gpa;
};

float gradePoint(float marks)
{
    if (marks >= 80)
        return 4.00;
    else if (marks >= 75)
        return 3.75;
    else if (marks >= 70)
        return 3.50;
    else if (marks >= 65)
        return 3.25;
    else if (marks >= 60)
        return 3.00;
    else if (marks >= 55)
        return 2.75;
    else if (marks >= 50)
        return 2.50;
    else if (marks >= 45)
        return 2.25;
    else if (marks >= 40)
        return 2.00;
    else
        return 0.00;
}

float calculateGPA(struct Student s)
{
    float totalPoints = 0, totalCredits = 0;
    for (int i = 0; i < s.subjects; i++)
    {
        totalPoints += gradePoint(s.marks[i]) * s.credits[i];
        totalCredits += s.credits[i];
    }
    return totalPoints / totalCredits;
}

void addStudent()
{
    FILE *fp = fopen("result.txt", "ab");
    struct Student s;

    printf("\nEnter Name: ");
    getchar();                            // previous newline clear
    fgets(s.name, sizeof(s.name), stdin); //   ?
    s.name[strcspn(s.name, "\n")] = '\0'; // newline remove    ?

    printf("Enter Roll: ");
    scanf("%d", &s.roll);

    printf("Enter Department: ");
    scanf("%s", s.dept);

    printf("Number of Subjects: ");
    scanf("%d", &s.subjects);

    for (int i = 0; i < s.subjects; i++)
    {
        printf("\nSubject %d Name: ", i + 1);
        getchar();
        fgets(s.subjectName[i], sizeof(s.subjectName[i]), stdin);
        s.subjectName[i][strcspn(s.subjectName[i], "\n")] = '\0';

        printf("Marks of %s: ", s.subjectName[i]);
        scanf("%f", &s.marks[i]);

        printf("Credit of %s: ", s.subjectName[i]);
        scanf("%f", &s.credits[i]);
    }

    s.gpa = calculateGPA(s);
    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("\n Student Result Added Successfully!\n");
}

void viewAll()
{
    FILE *fp = fopen("result.txt", "rb");
    struct Student s;

    printf("\n--- All Student Results ---\n");

    while (fread(&s, sizeof(s), 1, fp)) //   ?
    {

        printf("\nName: %s", s.name);
        printf("\nRoll: %d", s.roll);
        printf("\nDepartment: %s", s.dept);
        printf("\nCGPA: %.2f\n", s.gpa);

        printf("\n--- Subject Wise Result ---\n");

        for (int i = 0; i < s.subjects; i++)
        {
            printf("Subject %d: %s | Marks: %.2f | Credit: %.2f | GP: %.2f\n",
                   i + 1,
                   s.subjectName[i],
                   s.marks[i],
                   s.credits[i],
                   gradePoint(s.marks[i]));
        }

        printf("\n--------------------------\n");
    }

    fclose(fp);
}

void searchByRoll()
{
    FILE *fp = fopen("result.txt", "rb");
    struct Student s;
    int roll, found = 0;

    printf("\nEnter Roll to Search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp))
    {
        if (s.roll == roll)
        {
            printf("\nName: %s", s.name);
            printf("\nRoll: %d", s.roll);
            printf("\nDepartment: %s", s.dept);
            printf("\nGPA: %.2f\n", s.gpa);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n Result Not Found!\n");

    fclose(fp);
}

void meritList()
{
    FILE *fp = fopen("result.txt", "rb");
    struct Student s[100], temp;
    int count = 0;

    while (fread(&s[count], sizeof(s[count]), 1, fp))
    {
        count++;
    }
    fclose(fp);
    //          ??????
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (s[i].gpa < s[j].gpa)
            {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("\n--- Merit List ---\n");
    for (int i = 0; i < count; i++)
    {
        printf("%d. Roll: %d | Name: %s | GPA: %.2f\n",
               i + 1, s[i].roll, s[i].name, s[i].gpa);
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n====== University Result Processing System ======\n");
        printf("1. Add Student Result\n");
        printf("2. View All Results\n");
        printf("3. Search Result by Roll\n");
        printf("4. Generate Merit List\n");
        printf("5. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            viewAll();
            break;
        case 3:
            searchByRoll();
            break;
        case 4:
            meritList();
            break;
        case 5:
            printf("\nThank You!\n");
            break;
        default:
            printf("\nInvalid Choice!\n");
        }
    } while (choice != 5);

    return 0;
}
