
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#define MAX_RECORDS 100

MYSQL *conn;

// Clear input buffer
void clearInput(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Read a string
void readLine(char str[], int size)
{
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

// Read a number
int readNumber(void)
{
    int n;
    scanf("%d", &n);
    clearInput();
    return n;
}

// Escape special characters for SQL
void escapeSQL(char destination[], const char source[], unsigned long destinationSize)
{
    mysql_real_escape_string(conn, destination, source,
                             (unsigned long)strlen(source));
}

// Execute SQL query
int runQuery(const char query[])
{
    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

// Connect to database
void connect_to_database(void)
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed.\n");
        exit(1);
    }

    if (mysql_real_connect(conn, "127.0.0.1", "collegeuser",
                           "college123", "college", 3306, NULL, 0) == NULL)
    {
        printf("Database connection failed: %s\n", mysql_error(conn));
        exit(1);
    }

    printf("Connected to database successfully!\n");
}

// Include other modules
#include "employee.c"
#include "course.c"
#include "student.c"

int main(void)
{
    int choice;

    connect_to_database();

    loadEmployees();
    loadCourses();
    loadStudents();

    do
    {
        printf("\n===== COLLEGE MANAGEMENT SYSTEM =====\n");
        printf("1. Employee Services\n");
        printf("2. Course Services\n");
        printf("3. Student Services\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        choice = readNumber();

        switch (choice)
        {
            case 1:
                employeeMenu();
                break;

            case 2:
                courseMenu();
                break;

            case 3:
                studentMenu();
                break;

            case 0:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);

    mysql_close(conn);

    return 0;
}