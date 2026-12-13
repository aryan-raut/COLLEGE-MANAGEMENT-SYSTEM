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

struct Employee e[100];
int count = 0;


// Load employees from MySQL
int loadEmployees(struct Employee emp[])
{
    int loaded = 0;

    if (mysql_query(conn,
        "SELECT id, name, dept_id, dept_name, post, salary, address, age, phone "
        "FROM employee ORDER BY id")) {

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

        snprintf(emp[loaded].name, sizeof(emp[loaded].name),
                 "%s", row[1] ? row[1] : "");

        emp[loaded].dept_id = row[2] ? atoi(row[2]) : 0;

        snprintf(emp[loaded].dept_name, sizeof(emp[loaded].dept_name),
                 "%s", row[3] ? row[3] : "");

        snprintf(emp[loaded].post, sizeof(emp[loaded].post),
                 "%s", row[4] ? row[4] : "");

        emp[loaded].salary = row[5] ? atoi(row[5]) : 0;

        snprintf(emp[loaded].address, sizeof(emp[loaded].address),
                 "%s", row[6] ? row[6] : "");

        emp[loaded].age = row[7] ? atoi(row[7]) : 0;

        snprintf(emp[loaded].phone, sizeof(emp[loaded].phone),
                 "%s", row[8] ? row[8] : "");

        loaded++;
    }

    mysql_free_result(res);

    return loaded;
}


// Check whether Employee ID already exists
int findEmployeeIndex(int id)
{
    for (int i = 0; i < count; i++) {
        if (e[i].id == id)
            return i;
    }

    return -1;
}


// Insert employee into MySQL
int InsertEmployeeToDB(struct Employee *emp)
{
    char query[1200];

    char name[79];
    char dept_name[39];
    char post[49];
    char address[199];
    char phone[29];

    mysql_real_escape_string(conn, name, emp->name, strlen(emp->name));
    mysql_real_escape_string(conn, dept_name, emp->dept_name, strlen(emp->dept_name));
    mysql_real_escape_string(conn, post, emp->post, strlen(emp->post));
    mysql_real_escape_string(conn, address, emp->address, strlen(emp->address));
    mysql_real_escape_string(conn, phone, emp->phone, strlen(emp->phone));

    snprintf(query, sizeof(query),
        "INSERT INTO employee "
        "(id, name, dept_id, dept_name, post, salary, address, age, phone) "
        "VALUES (%d, '%s', %d, '%s', '%s', %d, '%s', %d, '%s')",

        emp->id, name, emp->dept_id, dept_name,
        post, emp->salary, address, emp->age, phone);

    if (mysql_query(conn, query)) {
        printf("Could not save to MySQL: %s\n", mysql_error(conn));
        return 0;
    }

    return 1;
}


// Update employee in MySQL
int Update_EmployeeInDB(struct Employee *emp, int old_id)
{
    char query[1200];

    char name[79];
    char dept_name[39];
    char post[49];
    char address[199];
    char phone[29];

    mysql_real_escape_string(conn, name, emp->name, strlen(emp->name));
    mysql_real_escape_string(conn, dept_name, emp->dept_name, strlen(emp->dept_name));
    mysql_real_escape_string(conn, post, emp->post, strlen(emp->post));
    mysql_real_escape_string(conn, address, emp->address, strlen(emp->address));
    mysql_real_escape_string(conn, phone, emp->phone, strlen(emp->phone));

    snprintf(query, sizeof(query),
        "UPDATE employee SET id = %d, name = '%s', dept_id = %d, "
        "dept_name = '%s', post = '%s', salary = %d, "
        "address = '%s', age = %d, phone = '%s' WHERE id = %d",

        emp->id, name, emp->dept_id, dept_name,
        post, emp->salary, address, emp->age, phone, old_id);

    if (mysql_query(conn, query)) {
        printf("Could not update in MySQL: %s\n", mysql_error(conn));
        return 0;
    }

    return 1;
}


// Delete employee from MySQL
int deleteEmployeeFromDB(int id)
{
    char query[100];

    snprintf(query, sizeof(query),
             "DELETE FROM employee WHERE id = %d", id);

    if (mysql_query(conn, query)) {
        printf("Could not delete from MySQL: %s\n", mysql_error(conn));
        return 0;
    }

    return 1;
}


// Insert Employee
void InsertEmployee(struct Employee *emp)
{
    if (count >= 100) {
        printf("\nNot Enough space\n");
        return;
    }

    struct Employee temp = {0};

    printf("\nEnter Employee Details %d:\n", count + 1);

    printf("ID: ");

    if (scanf("%d", &temp.id) != 1) {
        clearInput();
        printf("Invalid Employee ID\n");
        return;
    }

    clearInput();

    if (temp.id <= 0 || findEmployeeIndex(temp.id) != -1) {
        printf("Invalid or already-existing Employee ID\n");
        return;
    }

    printf("Name: ");
    readLine(temp.name, sizeof(temp.name));

    printf("Department ID: ");

    if (scanf("%d", &temp.dept_id) != 1) {
        clearInput();
        printf("Invalid Department ID\n");
        return;
    }

    clearInput();

    printf("Dept_Name: ");
    readLine(temp.dept_name, sizeof(temp.dept_name));

    printf("POST: ");
    readLine(temp.post, sizeof(temp.post));

    printf("Salary: ");

    if (scanf("%d", &temp.salary) != 1) {
        clearInput();
        printf("Invalid Salary\n");
        return;
    }

    clearInput();

    printf("Address: ");
    readLine(temp.address, sizeof(temp.address));

    printf("Age: ");

    if (scanf("%d", &temp.age) != 1) {
        clearInput();
        printf("Invalid Age\n");
        return;
    }

    clearInput();

    printf("Contact: ");
    readLine(temp.phone, sizeof(temp.phone));

    if (temp.name[0] == '\0') {
        printf("Employee name cannot be empty\n");
        return;
    }

    if (InsertEmployeeToDB(&temp)) {
        e[count] = temp;
        count++;

        printf("\nEmployee Added to Database!\n");
    }
}


// Print one employee
void printEmployee(struct Employee *emp)
{
    printf("ID         : %d\n", emp->id);
    printf("Name       : %s\n", emp->name);
    printf("Department : %d (%s)\n", emp->dept_id, emp->dept_name);
    printf("Post       : %s\n", emp->post);
    printf("Salary     : %d\n", emp->salary);
    printf("Address    : %s\n", emp->address);
    printf("Age        : %d\n", emp->age);
    printf("Phone      : %s\n", emp->phone);
}


// Display all employees
void printAllEmployees(struct Employee emp[], int total)
{
    if (total == 0) {
        printf("\nNo employees added yet\n");
        return;
    }

    printf("\n%-5s %-18s %-6s %-12s %-15s %-8s %-15s %-4s %-12s\n",
           "ID", "NAME", "Dept", "Dept_name", "Post",
           "Salary", "Address", "Age", "Phone");

    for (int i = 0; i < total; i++) {
        printf("%-5d %-18.18s %-6d %-12.12s %-15.15s %-8d %-15.15s %-4d %-12s\n",
               emp[i].id, emp[i].name, emp[i].dept_id,
               emp[i].dept_name, emp[i].post, emp[i].salary,
               emp[i].address, emp[i].age, emp[i].phone);
    }
}


// Linear search
void LinSearch(int n)
{
    int index = findEmployeeIndex(n);

    if (index != -1) {
        printf("\nEmployee Found!\n");
        printEmployee(&e[index]);
    }
    else {
        printf("\nEmployee Not Found!\n");
    }
}


// Update employee
void Update_Employee(int n)
{
    int field_choice;

    int index = findEmployeeIndex(n);

    if (index == -1) {
        printf("\nEmployee Not Found!\n");
        return;
    }

    struct Employee temp = e[index];
    int original_id = temp.id;

    do {
        printf("\n--- Update Menu for Employee ID %d ---\n", temp.id);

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

        if (scanf("%d", &field_choice) != 1) {
            clearInput();
            printf("Invalid choice\n");
            continue;
        }

        clearInput();

        switch (field_choice) {

            case 1:
                printf("Enter new ID: ");

                if (scanf("%d", &temp.id) != 1) {
                    clearInput();
                    printf("Invalid ID\n");
                    temp.id = original_id;
                    break;
                }

                clearInput();

                if (temp.id <= 0 ||
                    (findEmployeeIndex(temp.id) != -1 &&
                     findEmployeeIndex(temp.id) != index)) {

                    printf("Invalid or already-existing Employee ID\n");
                    temp.id = original_id;
                    break;
                }

                printf("ID updated!\n");
                break;

            case 2:
                printf("Enter new Name: ");
                readLine(temp.name, sizeof(temp.name));

                if (temp.name[0] == '\0') {
                    printf("Name cannot be empty\n");
                    break;
                }

                printf("Name updated!\n");
                break;

            case 3:
                printf("Enter new DEPT_ID: ");

                if (scanf("%d", &temp.dept_id) != 1) {
                    clearInput();
                    printf("Invalid Department ID\n");
                    break;
                }

                clearInput();
                printf("DEPT_ID updated!\n");
                break;

            case 4:
                printf("Enter new department: ");
                readLine(temp.dept_name, sizeof(temp.dept_name));
                printf("Department updated!\n");
                break;

            case 5:
                printf("Enter new POST: ");
                readLine(temp.post, sizeof(temp.post));
                printf("POST updated!\n");
                break;

            case 6:
                printf("Enter new Salary: ");

                if (scanf("%d", &temp.salary) != 1) {
                    clearInput();
                    printf("Invalid Salary\n");
                    break;
                }

                clearInput();
                printf("Salary updated!\n");
                break;

            case 7:
                printf("Enter new address: ");
                readLine(temp.address, sizeof(temp.address));
                printf("Address updated!\n");
                break;

            case 8:
                printf("Enter new Age: ");

                if (scanf("%d", &temp.age) != 1) {
                    clearInput();
                    printf("Invalid Age\n");
                    break;
                }

                clearInput();
                printf("Age updated!\n");
                break;

            case 9:
                printf("Enter new Contact: ");
                readLine(temp.phone, sizeof(temp.phone));
                printf("Contact updated!\n");
                break;

            case 0:
                if (Update_EmployeeInDB(&temp, original_id)) {
                    e[index] = temp;
                    printf("\nEmployee Updated in Database!\n");
                }
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (field_choice != 0);
}


// Delete employee
void Delete_Employee(int n)
{
    if (count == 0) {
        printf("\nNo Employee Records Found!\n");
        return;
    }

    int index = findEmployeeIndex(n);

    if (index == -1) {
        printf("\nEmployee Not Found!\n");
        return;
    }

    if (deleteEmployeeFromDB(n)) {

        for (int j = index; j < count - 1; j++) {
            e[j] = e[j + 1];
        }

        count--;

        printf("\nEmployee with ID %d Deleted Successfully!\n", n);
    }
}


// Employee Services Menu
void employeeMenu(void)
{
    int choice, n;

    do {
        printf("\n=== EMPLOYEE DATABASE ===\n");
        printf("1. Insert Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Linear Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("0. Back to Administration\n");

        printf("\nEnter choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid choice\n");
            continue;
        }

        clearInput();

        switch (choice) {

            case 1:
                InsertEmployee(&e[count]);
                break;

            case 2:
                printAllEmployees(e, count);
                break;

            case 3:
                printf("Enter employee ID: ");

                if (scanf("%d", &n) != 1) {
                    clearInput();
                    printf("Invalid ID\n");
                    break;
                }

                clearInput();
                LinSearch(n);
                break;

            case 4:
                printf("Enter employee ID: ");

                if (scanf("%d", &n) != 1) {
                    clearInput();
                    printf("Invalid ID\n");
                    break;
                }

                clearInput();
                Update_Employee(n);
                break;

            case 5:
                printf("Enter employee ID: ");

                if (scanf("%d", &n) != 1) {
                    clearInput();
                    printf("Invalid ID\n");
                    break;
                }

                clearInput();
                Delete_Employee(n);
                break;

            case 0:
                printf("\nReturning to Administration Menu\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 0);
}