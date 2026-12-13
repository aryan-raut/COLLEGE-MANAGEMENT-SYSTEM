struct Course {
    int course_id;
    char course_name[50];
    char duration[20];
    int fees, teacher_id;
};

struct Course courses[100];
int coursecount = 0;

void loadCourses(void)
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    coursecount = 0;

    if (mysql_query(conn, "SELECT * FROM course ORDER BY course_id")) {
        printf("%s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL) return;

    while ((row = mysql_fetch_row(res)) != NULL && coursecount < 100) {
        courses[coursecount].course_id = atoi(row[0]);
        snprintf(courses[coursecount].course_name, 50, "%s", row[1] ? row[1] : "");
        snprintf(courses[coursecount].duration, 20, "%s", row[2] ? row[2] : "");
        courses[coursecount].fees = atoi(row[3]);
        courses[coursecount].teacher_id = atoi(row[4]);
        coursecount++;
    }

    mysql_free_result(res);
}

int insertCourse(struct Course *c)
{
    char query[1000], name[101], duration[41];

    mysql_real_escape_string(conn, name, c->course_name, strlen(c->course_name));
    mysql_real_escape_string(conn, duration, c->duration, strlen(c->duration));

    snprintf(query, sizeof(query),
        "INSERT INTO course VALUES (%d,'%s','%s',%d,%d)",
        c->course_id, name, duration, c->fees, c->teacher_id);

    if (mysql_query(conn, query)) {
        printf("%s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

int updateCourseInDB(struct Course *c)
{
    char query[1000], name[101], duration[41];

    mysql_real_escape_string(conn, name, c->course_name, strlen(c->course_name));
    mysql_real_escape_string(conn, duration, c->duration, strlen(c->duration));

    snprintf(query, sizeof(query),
        "UPDATE course SET course_name='%s', duration='%s', fees=%d, teacher_id=%d WHERE course_id=%d",
        name, duration, c->fees, c->teacher_id, c->course_id);

    if (mysql_query(conn, query)) {
        printf("%s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

int deleteCourseFromDB(int id)
{
    char query[100];

    snprintf(query, sizeof(query),
        "DELETE FROM course WHERE course_id=%d", id);

    if (mysql_query(conn, query)) {
        printf("%s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

int teacherExists(struct Employee *e, int count, int id)
{
    for (int i = 0; i < count; i++)
        if (e[i].id == id) return 1;

    return 0;
}

int findCourseIndex(int id)
{
    for (int i = 0; i < coursecount; i++)
        if (courses[i].course_id == id) return i;

    return -1;
}

void AddCourse(struct Employee *e, int count)
{
    struct Course c = {0};

    if (coursecount >= 100) {
        printf("Course List Full\n");
        return;
    }

    printf("Course ID: ");
    if (scanf("%d", &c.course_id) != 1) {
        clearInput();
        printf("Invalid ID\n");
        return;
    }
    clearInput();

    if (c.course_id <= 0 || findCourseIndex(c.course_id) != -1) {
        printf("Invalid or Existing ID\n");
        return;
    }

    printf("Course Name: ");
    readLine(c.course_name, sizeof(c.course_name));

    printf("Duration: ");
    readLine(c.duration, sizeof(c.duration));

    printf("Fees: ");
    if (scanf("%d", &c.fees) != 1) {
        clearInput();
        printf("Invalid Fees\n");
        return;
    }

    printf("Teacher ID: ");
    if (scanf("%d", &c.teacher_id) != 1) {
        clearInput();
        printf("Invalid Teacher ID\n");
        return;
    }
    clearInput();

    if (!c.course_name[0] || !c.duration[0] || c.fees < 0) {
        printf("Invalid Details\n");
        return;
    }

    if (!teacherExists(e, count, c.teacher_id)) {
        printf("Teacher does not exist\n");
        return;
    }

    if (insertCourse(&c)) {
        courses[coursecount++] = c;
        printf("Course Added Successfully\n");
    }
}

void viewCourses(void)
{
    if (coursecount == 0) {
        printf("No Courses Available\n");
        return;
    }

    printf("\nID\tNAME\tDURATION\tFEES\tTEACHER ID\n");

    for (int i = 0; i < coursecount; i++)
        printf("%d\t%s\t%s\t%d\t%d\n",
            courses[i].course_id, courses[i].course_name,
            courses[i].duration, courses[i].fees,
            courses[i].teacher_id);
}

void searchCourse(void)
{
    int id, pos;

    printf("Enter Course ID: ");
    if (scanf("%d", &id) != 1) {
        clearInput();
        printf("Invalid ID\n");
        return;
    }
    clearInput();

    pos = findCourseIndex(id);

    if (pos == -1) {
        printf("Course Not Found\n");
        return;
    }

    printf("\nID: %d\nName: %s\nDuration: %s\nFees: %d\nTeacher ID: %d\n",
        courses[pos].course_id, courses[pos].course_name,
        courses[pos].duration, courses[pos].fees,
        courses[pos].teacher_id);
}

void UpdateCourse(struct Employee *e, int count)
{
    int id, pos, choice = -1;
    struct Course c;

    printf("Enter Course ID: ");
    if (scanf("%d", &id) != 1) {
        clearInput();
        return;
    }
    clearInput();

    pos = findCourseIndex(id);

    if (pos == -1) {
        printf("Course Not Found\n");
        return;
    }

    c = courses[pos];

    do {
        printf("\n1. Name\n2. Duration\n3. Fees\n4. Teacher ID\n0. Save and Exit\nChoice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            choice = -1;
            printf("Invalid Choice\n");
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                printf("New Name: ");
                readLine(c.course_name, sizeof(c.course_name));
                break;

            case 2:
                printf("New Duration: ");
                readLine(c.duration, sizeof(c.duration));
                break;

            case 3:
                printf("New Fees: ");
                if (scanf("%d", &c.fees) != 1 || c.fees < 0) {
                    printf("Invalid Fees\n");
                    c.fees = courses[pos].fees;
                }
                clearInput();
                break;

            case 4:
                printf("New Teacher ID: ");
                if (scanf("%d", &id) != 1) {
                    clearInput();
                    break;
                }
                clearInput();

                if (teacherExists(e, count, id))
                    c.teacher_id = id;
                else
                    printf("Teacher Not Found\n");
                break;

            case 0:
                if (updateCourseInDB(&c)) {
                    courses[pos] = c;
                    printf("Course Updated\n");
                }
                break;

            default:
                printf("Invalid Choice\n");
        }
    } while (choice != 0);
}

void DeleteCourse(void)
{
    int id, pos;

    printf("Enter Course ID: ");
    if (scanf("%d", &id) != 1) {
        clearInput();
        return;
    }
    clearInput();

    pos = findCourseIndex(id);

    if (pos == -1) {
        printf("Course Not Found\n");
        return;
    }

    if (deleteCourseFromDB(id)) {
        for (int i = pos; i < coursecount - 1; i++)
            courses[i] = courses[i + 1];

        coursecount--;
        printf("Course Deleted\n");
    }
}

void courseMenu(struct Employee *e, int count)
{
    int choice = -1;

    do {
        printf("\n===== COURSE SERVICES =====\n");
        printf("1. Add Course\n2. View Courses\n3. Search Course\n");
        printf("4. Update Course\n5. Delete Course\n0. Exit\nChoice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            choice = -1;
            printf("Invalid Choice\n");
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: AddCourse(e, count); break;
            case 2: viewCourses(); break;
            case 3: searchCourse(); break;
            case 4: UpdateCourse(e, count); break;
            case 5: DeleteCourse(); break;
            case 0: printf("Returning to Main Menu\n"); break;
            default: printf("Invalid Choice\n");
        }
    } while (choice != 0);
}