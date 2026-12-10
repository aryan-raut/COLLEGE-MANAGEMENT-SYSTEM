struct Student {
    int id;
    char name[51];
    char phone[11];
    int year;
    int course_id;
};

struct Student students[MAX_RECORDS];
int studentCount = 0;

int findStudentIndex(int id)
{
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id)
            return i;
    }
    return -1;
}

int courseExists(int id)
{
    return findCourseIndex(id) != -1;
}

void addStudent(void)
{
    struct Student s;

    if (studentCount >= MAX_RECORDS) {
        printf("Student list is full.\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    clearInput();

    if (s.id <= 0 || findStudentIndex(s.id) != -1) {
        printf("Invalid or already-existing Student ID.\n");
        return;
    }

    printf("Enter Student Name: ");
    readLine(s.name, sizeof(s.name));

    printf("Enter Phone Number: ");
    readLine(s.phone, sizeof(s.phone));

    printf("Enter Academic Year: ");
    scanf("%d", &s.year);
    clearInput();

    printf("Enter Course ID: ");
    scanf("%d", &s.course_id);
    clearInput();

    if (s.name[0] == '\0' || s.year <= 0) {
        printf("Student name is required and academic year must be positive.\n");
        return;
    }

    if (!courseExists(s.course_id)) {
        printf("Course ID does not exist. Add the course first.\n");
        return;
    }

    students[studentCount] = s;
    studentCount++;

    printf("Student added successfully.\n");
}

void viewStudents(void)
{
    if (studentCount == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n%-8s %-25s %-13s %-8s %-10s\n",
           "ID", "NAME", "PHONE", "YEAR", "COURSE ID");

    for (int i = 0; i < studentCount; i++) {
        printf("%-8d %-25.25s %-13s %-8d %-10d\n",
            students[i].id,
            students[i].name,
            students[i].phone,
            students[i].year,
            students[i].course_id);
    }
}

void searchStudent(void)
{
    int id, index;

    printf("Enter Student ID to search: ");
    scanf("%d", &id);
    clearInput();

    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("\nStudent ID  : %d\n", students[index].id);
    printf("Name        : %s\n", students[index].name);
    printf("Phone       : %s\n", students[index].phone);
    printf("Year        : %d\n", students[index].year);
    printf("Course ID   : %d\n", students[index].course_id);
}

void updateStudent(void)
{
    int id, index, choice, value;
    char input[51];

    printf("Enter Student ID to update: ");
    scanf("%d", &id);
    clearInput();

    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    do {
        printf("\n====== UPDATE STUDENT ======\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Academic Year\n");
        printf("4. Course ID\n");
        printf("0. Done\n");

        printf("Enter choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1:
                printf("Enter new name: ");
                readLine(input, sizeof(input));

                if (input[0] == '\0') {
                    printf("Name cannot be empty.\n");
                    break;
                }

                strcpy(students[index].name, input);

                printf("Name updated successfully.\n");
                break;

            case 2:
                printf("Enter new phone: ");
                readLine(students[index].phone,
                         sizeof(students[index].phone));

                printf("Phone updated successfully.\n");
                break;

            case 3:
                printf("Enter new academic year: ");
                scanf("%d", &value);
                clearInput();

                if (value <= 0) {
                    printf("Academic year must be positive.\n");
                    break;
                }

                students[index].year = value;

                printf("Academic year updated successfully.\n");
                break;

            case 4:
                printf("Enter new Course ID: ");
                scanf("%d", &value);
                clearInput();

                if (!courseExists(value)) {
                    printf("Course ID does not exist.\n");
                    break;
                }

                students[index].course_id = value;

                printf("Course ID updated successfully.\n");
                break;

            case 0:
                printf("Update completed.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);
}

void deleteStudent(void)
{
    int id, index;

    printf("Enter Student ID to delete: ");
    scanf("%d", &id);
    clearInput();

    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    for (int i = index; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }

    studentCount--;

    printf("Student deleted successfully.\n");
}

void studentMenu(void)
{
    int choice;

    do {
        printf("\n===== STUDENT SERVICES =====\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Back to Administration\n");

        printf("Enter choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }

    } while (choice != 0);
}
