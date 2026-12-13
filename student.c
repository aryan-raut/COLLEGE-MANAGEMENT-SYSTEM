//struct of student.
struct Student {
    int id;
    char name[51];
    char phone[15];//changes change this from 11 to 15 cuz some times user may enter +91 and space.
    int year;
    int course_id;
};

struct Student students[MAX_RECORDS];
int studentCount = 0;

//to load the record of student from database to array.
void loadStudents(void)
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    studentCount = 0;
    if (mysql_query(conn,"SELECT id, name, phone, `year`, course_id FROM student ORDER BY id")) {

        printf("Load failed: %s\n", mysql_error(conn));
        return;
    }
    res = mysql_store_result(conn);
    if (res == NULL) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }
    while (studentCount < MAX_RECORDS && (row = mysql_fetch_row(res)) != NULL) {
        students[studentCount].id = atoi(row[0]);
        snprintf(students[studentCount].name, sizeof(students[studentCount].name), "%s", row[1] ? row[1] : "");
        snprintf(students[studentCount].phone, sizeof(students[studentCount].phone), "%s", row[2] ? row[2] : "");
        students[studentCount].year =  row[3] ? atoi(row[3]) : 0;
        students[studentCount].course_id = row[4] ? atoi(row[4]) : 0;
        studentCount++;
    }
    mysql_free_result(res);
}

// insert student data to databse.
int insertStudent(struct Student *s)
{
    char query[1000];//change it to 1000 reason agar kuch bada name or no hota hai toh woh kuch data drop na kare.
    char name[101];
    char phone[31];// so make it 31 2x of og size reason is using of this funct mysql_real_escape_string()

    if (mysql_real_escape_string(conn, name, s->name, strlen(s->name)) == (unsigned long)-1 || mysql_real_escape_string(conn, phone, s->phone,strlen(s->phone)) == (unsigned long)-1) {
        printf("Unable to escape student details.\n");
        return 0;
    }
    snprintf(query, sizeof(query),"INSERT INTO student (id, name, phone, `year`, course_id) VALUES (%d, '%s', '%s', %d, %d)",s->id, name, phone,s->year, s->course_id);//removed unnessary "".
    if (mysql_query(conn, query)) {
        printf("Could not save to MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

//update student data in database.
int updateStudentInDB(struct Student *s)
{
    char query[1000];//change it to 1000 reason agar kuch bada name or no hota hai toh woh kuch data drop na kare.
    char name[101];
    char phone[31];// so make it 31 2x of og size reason is using of this funct mysql_real_escape_string() 

    if (mysql_real_escape_string(conn, name, s->name, strlen(s->name)) == (unsigned long)-1 || mysql_real_escape_string(conn, phone, s->phone,  strlen(s->phone)) == (unsigned long)-1) {
        printf("Unable to escape student details.\n");
        return 0;
    }
    snprintf(query, sizeof(query),"UPDATE student SET name = '%s', phone = '%s',`year` = %d, course_id = %d WHERE id = %d",name, phone,s->year, s->course_id, s->id);//removed  unnessary "".
    if (mysql_query(conn, query)) {
        printf("Could not update MySQL: %s\n",mysql_error(conn));
        return 0;
    }
    return 1;
}

//delete student data from database.
int deleteStudentFromDB(int id)
{
    char query[100];
    snprintf(query, sizeof(query),"DELETE FROM student WHERE id = %d", id);
    if (mysql_query(conn, query)) {
        printf("Could not delete from MySQL: %s\n",mysql_error(conn));
        return 0;
    }
    return 1;
}

//find studnet index in array using id
int findStudentIndex(int id)
{
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id)
            return i;
    }
    return -1;
}

//check if course exists in the courses array using course id.
int courseExists(int id)
{
    return findCourseIndex(id) != -1;
}

//
void addStudent(void)
{
    struct Student s = {0};
    if (studentCount >= MAX_RECORDS) {
        printf("Student list is full.\n");
        return;
    }
    printf("Enter Student ID: ");
    if (scanf("%d", &s.id) != 1) {
        clearInput();
        printf("Invalid Student ID.\n");
        return;
    }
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
    if (scanf("%d", &s.year) != 1) {
        clearInput();
        printf("Invalid year.\n");
        return;
    }
    clearInput();
    printf("Enter Course ID: ");
    if (scanf("%d", &s.course_id) != 1) {
        clearInput();
        printf("Invalid Course ID.\n");
        return;
    }
    clearInput();
    if (s.name[0] == '\0' || s.year <= 0) {
        printf("Invalid student name or academic year.\n");
        return;
    }
    if (!courseExists(s.course_id)) {
        printf("Course ID does not exist. Add course first.\n");
        return;
    }
    if (insertStudent(&s) == 1) {
        students[studentCount] = s;
        studentCount++;
        printf("Student added successfully.\n");
    }
}
void viewStudents(void)
{
    if (studentCount == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n%-8s %-25s %-15s %-8s %-10s\n","ID", "NAME", "PHONE", "YEAR", "COURSE ID");//changed phone from 13 to 15 to fit the column width properly.
    for (int i = 0; i < studentCount; i++) {
        printf("%-8d %-25.25s %-15s %-8d %-10d\n",students[i].id, students[i].name,students[i].phone,students[i].year,
            students[i].course_id);
    }
}
void searchStudent(void)
{
    int id, index;

    printf("Enter Student ID to search: ");

    if (scanf("%d", &id) != 1) {
        clearInput();
        printf("Invalid ID.\n");
        return;
    }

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

    if (scanf("%d", &id) != 1) {
        clearInput();
        printf("Invalid ID.\n");
        return;
    }

    clearInput();

    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    struct Student s = students[index];

    do {
        printf("\n====== UPDATE STUDENT ======\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Academic Year\n");
        printf("4. Course ID\n");
        printf("0. Done\n");
        printf("Enter choice: ");

        choice = -1;

        if (scanf("%d", &choice) == EOF)
            return;

        clearInput();
        switch (choice) {
            case 1:
                printf("Enter new name: ");
                readLine(input, sizeof(input));
                if (input[0] == '\0') {
                    printf("Name cannot be empty.\n");
                    break;
                }
                //strcpy(s.name, input); ye buffer overflow ka problem deta hai.
                snprintf(s.name, sizeof(s.name), "%s", input);
                printf("Name change recorded.\n");
                break;
            case 2:
                printf("Enter new phone: ");
                //readLine(s.phone, sizeof(s.phone)); mistake agar koi no na dale blank rehene toh direct update ho jayga.
                readLine(input, sizeof(input));
                if (input[0] == '\0') {
                    printf("Phone cannot be empty.\n");
                    break;
                }
                snprintf(s.phone, sizeof(s.phone), "%s", input);
                printf("Phone change recorded.\n");
                break;
            case 3:
                printf("Enter new academic year: ");
                value = 0;
                scanf("%d", &value);
                clearInput();
                if (value <= 0) {
                    printf("Academic year must be positive.\n");
                    break;
                }
                s.year = value;
                printf("Academic year change recorded.\n");
                break;
            case 4:
                printf("Enter new Course ID: ");
                value = -1;
                scanf("%d", &value);
                clearInput();
                if (!courseExists(value)) {
                    printf("Course ID does not exist.\n");
                    break;
                }
                s.course_id = value;
                printf("Course ID change recorded.\n");
                break;
            case 0:
                if (updateStudentInDB(&s) == 1) {
                    students[index] = s;
                    printf("Student updated successfully.\n");
                }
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

    if (scanf("%d", &id) != 1) {
        clearInput();
        printf("Invalid ID.\n");
        return;
    }
    clearInput();
    index = findStudentIndex(id);
    if (index == -1) {
        printf("Student not found.\n");
        return;
    }
    if (deleteStudentFromDB(id) == 1) {
        for (int i = index; i < studentCount - 1; i++) {
            students[i] = students[i + 1];
        }
        studentCount--;
        printf("Student deleted successfully.\n");
    }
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
        choice = -1;
        if (scanf("%d", &choice) == EOF)
            return;
        clearInput();
        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);
}