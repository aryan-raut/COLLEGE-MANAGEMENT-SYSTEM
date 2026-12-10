#include <stdio.h>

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

    count++;
    printf("\nEmployee Added!\n");
}

int findEmployee(struct Employee emp[], int total, int id) {
    for (int i = 0; i < total; i++) {
        if (emp[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printEmployee(struct Employee *emp) {
    printf("ID          : %d\n", emp->id);
    printf("Name        : %s\n", emp->name);
    printf("Department  : %d (%s)\n", emp->dept_id, emp->dept_name);
    printf("Post        : %s\n", emp->post);
    printf("Salary      : %d\n", emp->salary);
    printf("Address     : %s\n", emp->address);
    printf("Age         : %d\n", emp->age);
    printf("Phone       : %s\n", emp->phone);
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
            do {
                printf("\n--- Update Menu for Employee ID %d ---\n", n);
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
                        printf("\nFinished updating Employee ID %d.\n", n);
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
            for (int j = i; j < count - 1; j++) {
                e[j] = e[j + 1];
            }
            count--;
            printf("\nEmployee with ID %d Deleted Successfully!\n", n);
            return;
        }
    }
    printf("\nEmployee Not Found!\n");
}

int main() {
    int choice, n, index;

    do {
        printf("\n=== EMPLOYEE DATABASE ===\n");
        printf("1. Insert Employee\n");
        printf("2. Find Employee (Index & Print)\n");
        printf("3. Display All Employees\n");
        printf("4. Linear Search Employee\n");
        printf("5. Update Employee\n");
        printf("6. Delete Employee\n");
        printf("0. Exit\n");

        printf("\nEnter choice: ");
        scanf("%d", &choice);
        ClearInput();

        switch (choice) {
            case 1:
                InsertEmployee(&e[count]);
                break;

            case 2:
                printf("Enter employee ID: ");
                scanf("%d", &n);
                ClearInput();
                index = findEmployee(e, count, n);
                if (index != -1) {
                    printf("\nEmployee Found at index %d:\n", index);
                    printEmployee(&e[index]);
                } else {
                    printf("\nEmployee Not Found!\n");
                }
                break;

            case 3:
                printAllEmployees(e, count);
                break;

            case 4:
                printf("Enter employee ID: ");
                scanf("%d", &n);
                ClearInput();
                LinSearch(n);
                break;

            case 5:
                printf("Enter employee ID: ");
                scanf("%d", &n);
                ClearInput();
                Update_Employee(n);
                break;

            case 6:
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
