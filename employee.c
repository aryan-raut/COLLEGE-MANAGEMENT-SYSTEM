#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

struct Employee {
    int id;
    char name[40];
    int dept_id;
    char dept_name[20];
    char post[25];
    int salary;
    char address[100];
    int age;
    char phone[15];
};

MYSQL *conn;
struct Employee e[100];
int count = 0;

void connectDB() {
    conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("mysql_init failed\n");
        exit(1);
    }
    // Make sure to replace with your actual password
    if (mysql_real_connect(conn, "127.0.0.1", "collegeuser", "college123", "college", 3306, NULL, 0) == NULL) {
        printf("Connection failed: %s\n", mysql_error(conn));
        exit(1);
    }
}

int loadEmployees(struct Employee emp[]) {
    int loaded = 0;
    if (mysql_query(conn, "SELECT id, name, dept_id, dept_name, post, salary, address, age, phone FROM employee")) {
        printf("Load failed: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (res == NULL) {
        printf("Store result failed: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL && loaded < 100) {
        emp[loaded].id = row[0] ? atoi(row[0]) : 0;
        snprintf(emp[loaded].name, sizeof(emp[loaded].name), "%s", row[1] ? row[1] : "");
        emp[loaded].dept_id = row[2] ? atoi(row[2]) : 0;
        snprintf(emp[loaded].dept_name, sizeof(emp[loaded].dept_name), "%s", row[3] ? row[3] : "");
        snprintf(emp[loaded].post, sizeof(emp[loaded].post), "%s", row[4] ? row[4] : "");
        emp[loaded].salary = row[5] ? atoi(row[5]) : 0;
        snprintf(emp[loaded].address, sizeof(emp[loaded].address), "%s", row[6] ? row[6] : "");
        emp[loaded].age = row[7] ? atoi(row[7]) : 0;
        snprintf(emp[loaded].phone, sizeof(emp[loaded].phone), "%s", row[8] ? row[8] : "");
        loaded++;
    }
    mysql_free_result(res);
    return loaded;
}

int InsertEmployeeToDB(struct Employee *emp) {
    char query[500];
    snprintf(query, sizeof(query),
             "INSERT INTO employee (id, name, dept_id, dept_name, post, salary, address, age, phone) "
             "VALUES (%d, '%s', %d, '%s', '%s', %d, '%s', %d, '%s')",
             emp->id, emp->name, emp->dept_id, emp->dept_name,
             emp->post, emp->salary, emp->address, emp->age, emp->phone);

    if (mysql_query(conn, query)) {
        printf("Could not save to MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

int Update_EmployeeInDB(struct Employee *emp, int old_id) {
    char query[500];
    snprintf(query, sizeof(query),
             "UPDATE employee SET id = %d, name = '%s', dept_id = %d, dept_name = '%s', "
             "post = '%s', salary = %d, address = '%s', age = %d, phone = '%s' WHERE id = %d",
             emp->id, emp->name, emp->dept_id, emp->dept_name,
             emp->post, emp->salary, emp->address, emp->age, emp->phone, old_id);

    if (mysql_query(conn, query)) {
        printf("Could not update in MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

int deleteEmployeeFromDB(int id) {
    char query[100];
    snprintf(query, sizeof(query), "DELETE FROM employee WHERE id = %d", id);

    if (mysql_query(conn, query)) {
        printf("Could not delete from MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

void ClearInput() {
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

void readLine(char ch[], int size) {
    fgets(ch, size, stdin);
    int i = 0;
    while (ch[i] != '\0' && ch[i] != '\n') {
        i++;
    }
    if (ch[i] == '\n') {
        ch[i] = '\0';
    } else {
        ClearInput();
    }
}

void InsertEmployee(struct Employee *emp) {
    if (count == 100) {
        printf("\nNot Enough space\n");
        return;
    }
    printf("\nEnter Employee Details %d:\n", count + 1);
    printf("ID: ");
    scanf("%d", &emp->id);
    ClearInput();

    printf("Name: ");
    readLine(emp->name, sizeof(emp->name));

    printf("Department ID: ");
    scanf("%d", &emp->dept_id);
    ClearInput();

    printf("Dept_Name: ");
    readLine(emp->dept_name, sizeof(emp->dept_name));

    printf("POST: ");
    readLine(emp->post, sizeof(emp->post));

    printf("Salary: ");
    scanf("%d", &emp->salary);
    ClearInput();

    printf("Address: ");
    readLine(emp->address, sizeof(emp->address));

    printf("Age: ");
    scanf("%d", &emp->age);
    ClearInput();

    printf("Contact: ");
    readLine(emp->phone, sizeof(emp->phone));

    if (InsertEmployeeToDB(emp)) {
        count++;
        printf("\nEmployee Added to Database!\n");
    }
}

void printEmployee(struct Employee *emp) {
    printf("ID         : %d\n", emp->id);
    printf("Name       : %s\n", emp->name);
    printf("Department : %d (%s)\n", emp->dept_id, emp->dept_name);
    printf("Post       : %s\n", emp->post);
    printf("Salary     : %d\n", emp->salary);
    printf("Address    : %s\n", emp->address);
    printf("Age        : %d\n", emp->age);
    printf("Phone      : %s\n", emp->phone);
}

void printAllEmployees(struct Employee emp[], int total) {
    if (total == 0) {
        printf("\nNo employees added yet\n");
        return;
    }
    printf("\n%-5s %-18s %-6s %-12s %-15s %-8s %-15s %-4s %-12s\n",
           "ID", "NAME", "Dept", "Dept_name", "Post", "Salary", "Address", "Age", "Phone");
    for (int i = 0; i < total; i++) {
        printf("%-5d %-18s %-6d %-12s %-15s %-8d %-15s %-4d %-12s\n",
               emp[i].id, emp[i].name, emp[i].dept_id, emp[i].dept_name,
               emp[i].post, emp[i].salary, emp[i].address, emp[i].age, emp[i].phone);
    }
}

void LinSearch(int n) {
    for (int i = 0; i < count; i++) {
        if (e[i].id == n) {
            printf("\nEmployee Found!\n");
            printEmployee(&e[i]);
            return;
        }
    }
    printf("\nEmployee Not Found!\n");
}

void Update_Employee(int n) {
    int field_choice;
    for (int i = 0; i < count; i++) {
        if (e[i].id == n) {
            int original_id = e[i].id;
            do {
                printf("\n--- Update Menu for Employee ID %d ---\n", e[i].id);
                printf("1. ID\n");
                printf("2. Name\n");
                printf("3. DEPT_ID\n");
                printf("4. DEPT_name\n");
                printf("5. Post\n");
                printf("6. Salary\n");
                printf("7. Address\n");
                printf("8. Age\n");
                printf("9. Phone\n");
                printf("0. Done Updating\n");
                printf("\nWhich field do you want to update? ");
                scanf("%d", &field_choice);
                ClearInput();

                switch (field_choice) {
                    case 1:
                        printf("Enter new ID: ");
                        scanf("%d", &e[i].id);
                        ClearInput();
                        printf("ID updated!\n");
                        break;
                    case 2:
                        printf("Enter new Name: ");
                        readLine(e[i].name, sizeof(e[i].name));
                        printf("Name updated!\n");
                        break;
                    case 3:
                        printf("Enter new DEPT_ID: ");
                        scanf("%d", &e[i].dept_id);
                        ClearInput();
                        printf("DEPT_ID updated!\n");
                        break;
                    case 4:
                        printf("Enter new department: ");
                        readLine(e[i].dept_name, sizeof(e[i].dept_name));
                        printf("Department updated!\n");
                        break;
                    case 5:
                        printf("Enter new POST: ");
                        readLine(e[i].post, sizeof(e[i].post));
                        printf("POST updated!\n");
                        break;
                    case 6:
                        printf("Enter new Salary: ");
                        scanf("%d", &e[i].salary);
                        ClearInput();
                        printf("Salary updated!\n");
                        break;
                    case 7:
                        printf("Enter new address: ");
                        readLine(e[i].address, sizeof(e[i].address));
                        printf("Address updated!\n");
                        break;
                    case 8:
                        printf("Enter new Age: ");
                        scanf("%d", &e[i].age);
                        ClearInput();
                        printf("Age updated!\n");
                        break;
                    case 9:
                        printf("Enter new Contact: ");
                        readLine(e[i].phone, sizeof(e[i].phone));
                        printf("Contact updated!\n");
                        break;
                    case 0:
                        if (Update_EmployeeInDB(&e[i], original_id)) {
                            printf("\nEmployee Updated in Database!\n");
                        }
                        break;
                    default:
                        printf("\nInvalid choice! Try again.\n");
                }
            } while (field_choice != 0);
            return;
        }
    }
    printf("\nEmployee Not Found!\n");
}

void Delete_Employee(int n) {
    if (count == 0) {
        printf("\nNo Employee Records Found!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        if (e[i].id == n) {
            if (deleteEmployeeFromDB(n)) {
                for (int j = i; j < count - 1; j++) {
                    e[j] = e[j + 1];
                }
                count--;
                printf("\nEmployee with ID %d Deleted Successfully!\n", n);
            }
            return;
        }
    }
    printf("\nEmployee Not Found!\n");
}

int main() 
{
connectDB();
count = loadEmployees(e);
printf("Loaded %d employee(s) from database.\n", count);
 
    int choice, n, index;

    do {
        printf("\n=== EMPLOYEE DATABASE ===\n");
        printf("1. Insert Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Linear Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("0. Exit\n");

        printf("\nEnter choice: ");
        scanf("%d", &choice);
        ClearInput();

        switch (choice) {
            case 1:
                InsertEmployee(&e[count]);
                break;

            case 2:
                printAllEmployees(e, count);
                break;

            case 3:
                printf("Enter employee ID: ");
                scanf("%d", &n);
                ClearInput();
                LinSearch(n);
                break;

            case 4:
                printf("Enter employee ID: ");
                scanf("%d", &n);
                ClearInput();
                Update_Employee(n);
                break;

            case 5:
                printf("Enter employee ID: ");
                scanf("%d", &n);
                ClearInput();
                Delete_Employee(n);
                break;

            case 0:
                printf("\nProgram Exited.\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }
    } while (choice != 0);

    return 0;
}
