#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100

struct Student
{
    int id;
    char name[51];
    char phone[11];
    int year;
    int course_id;
};

struct Student students[MAX_STUDENTS];
int studentCount = 0;

// Clear input buffer
void clearInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Accept string with spaces
void readLine(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL)
        exit(0);

    if (strchr(str, '\n') != NULL)
        str[strcspn(str, "\n")] = '\0';
    else
        clearInput();
}

// Accept integer input
int readNumber(void)
{
    int n, result;

    while ((result = scanf("%d", &n)) != 1)
    {
        if (result == EOF)
            exit(0);

        clearInput();
        printf("Enter a valid number: ");
    }

    clearInput();
    return n;
}

// Find student index using linear search
int findStudentIndex(int id)
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == id)
            return i;
    }

    return -1;
}

// Check whether course exists
int courseExists(int id)
{
    int courseIds[] = {101, 102, 103, 104};

    for (int i = 0; i < 4; i++)
    {
        if (courseIds[i] == id)
            return 1;
    }

    return 0;
}

// 1. Add Student
void addStudent(void)
{
    if (studentCount == MAX_STUDENTS)
    {
        printf("Student array is full!\n");
        return;
    }

    struct Student s;

    printf("\nEnter Student ID: ");
    s.id = readNumber();

    if (findStudentIndex(s.id) != -1)
    {
        printf("Student ID already exists!\n");
        return;
    }

    printf("Enter Name: ");
    readLine(s.name, sizeof(s.name));

    printf("Enter Phone Number: ");
    readLine(s.phone, sizeof(s.phone));

    printf("Enter Academic Year: ");
    s.year = readNumber();

    printf("Enter Course ID (101-104): ");
    s.course_id = readNumber();

    if (!courseExists(s.course_id))
    {
        printf("Course ID does not exist!\n");
        return;
    }

    students[studentCount] = s;
    studentCount++;

    printf("Student added successfully!\n");
}

// Print table heading
void printStudentHeader(void)
{
    printf("\n%-8s %-50s %-12s %-8s %-10s\n", "ID", "Name", "Phone", "Year", "Course ID");

    printf("------------------------------------------------" "--------------------------------------------\n");
}

// Print individual student
void printStudent(struct Student s)
{
    printf("%-8d %-50s %-12s %-8d %-10d\n",  s.id,   s.name,   s.phone, s.year, s.course_id);
}

// 2. View All Students
void viewStudents(void)
{
    if (studentCount == 0)
    {
        printf("No student records found!\n");
        return;
    }

    printStudentHeader();

    for (int i = 0; i < studentCount; i++)
    {
        printStudent(students[i]);
    }

    printf("Total Students: %d\n", studentCount);
}

// 3. Search Student
void searchStudent(void)
{
    printf("Enter Student ID to search: ");
    int index = findStudentIndex(readNumber());

    if (index == -1)
    {
        printf("Student not found!\n");
        return;
    }

    printStudentHeader();
    printStudent(students[index]);
}

// 4. Update Student
void updateStudent(void)
{
    int choice, newCourse;

    printf("Enter Student ID to update: ");
    int index = findStudentIndex(readNumber());

    if (index == -1)
    {
        printf("Student not found!\n");
        return;
    }

    do
    {
        printf("\n====== UPDATE STUDENT ======\n");
        printf("1. Update Name\n");
        printf("2. Update Phone\n");
        printf("3. Update Year\n");
        printf("4. Update Course ID\n");
        printf("0. Done\n");

        printf("Enter your choice: ");
        choice = readNumber();

        switch (choice)
        {
            case 1:
                printf("Enter New Name: ");

                readLine(students[index].name, sizeof(students[index].name));

                printf("Name updated!\n");
                break;

            case 2:
                printf("Enter New Phone: ");

                readLine(students[index].phone, sizeof(students[index].phone));

                printf("Phone updated!\n");
                break;

            case 3:
                printf("Enter New Year: ");
                students[index].year = readNumber();

                printf("Year updated!\n");
                break;

            case 4:
                printf("Enter New Course ID (101-104): ");
                newCourse = readNumber();

                if (courseExists(newCourse))
                {
                    students[index].course_id = newCourse;

                    printf("Course updated!\n");
                }
                else
                {
                    printf("Course ID does not exist!\n");
                }

                break;

            case 0:
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);
}

// 5. Delete Student
void deleteStudent(void)
{
    printf("Enter Student ID to delete: ");
    int index = findStudentIndex(readNumber());

    if (index == -1)
    {
        printf("Student not found!\n");
        return;
    }

    // Shift remaining students
    for (int i = index; i < studentCount - 1; i++)
    {
        students[i] = students[i + 1];
    }

    studentCount--;

    printf("Student deleted successfully!\n");
}

// Student Management Menu
void studentMenu(void)
{
    int choice;

    do
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        choice = readNumber();

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 0:
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);
}

// Main Function
int main(void)
{
    studentMenu();

    return 0;
}
