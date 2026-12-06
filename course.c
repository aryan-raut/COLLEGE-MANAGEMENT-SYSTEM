#include<stdio.h>
struct Employee {
    int id;
    char name[50];
    int dept_id;
    char address[100];
    char post[30];
    int age;
    int salary;
    char phone[11];
};
struct Course {
    int course_id;
    char course_name[50];
    char duration[20];
    int fees;
    int teacher_id;  
};
struct Course courses[100];
int coursecount=0;

void clearInput() {
    int c = getchar();
    while (c != '\n')
        c = getchar();
}

void readLine(char str[], int size) {
    fgets(str, size, stdin);
    int i = 0;
    while(str[i] != '\0' && str[i] != '\n')
        i++;
    if(str[i] == '\n') 
        str[i] = '\0';
    else
        clearInput();

}


int teacherExists(struct Employee *e,int count,int id)
{
    for(int i=0;i<count;i++)
    {
    if(e[i].id==id)
        return 1;
    }
    return 0;
}


int findCourseIndex(int id)
{
    for(int i=0;i<coursecount;i++)
    {
        if(courses[i].course_id==id)
        return i;
    }
    return -1;
}


void AddCourse(struct Employee *e,int count)
{
    struct Course c;
    if(coursecount==100)
    {
        printf("Course List is Full\n");
        return;
    }
    printf("Course Id: ");
    scanf("%d",&c.course_id);
    clearInput();
    if(findCourseIndex(c.course_id)!=-1)
    {
    printf("Course Id already exists\n");
    return;
    }
    printf("Enter Couse Name: ");
    readLine(c.course_name,sizeof(c.course_name));
    printf("Duration  of Course: ");
    readLine(c.duration,sizeof(c.duration));
    printf("Enter Fees: ");
    scanf("%d",&c.fees);
    clearInput();
    if (c.fees<0)
    {
        printf("Invalid Amount\n");
        return;
    }
    
    printf("Id of Teacher for allocated Course: ");
    scanf("%d",&c.teacher_id);
    clearInput();
    if(teacherExists(e,count,c.teacher_id)==0)
    {
        printf("Teacher Id does not exists\n");
        return;
    }
    courses[coursecount]=c;
    coursecount++;
    printf("Course added successfully\n");
}


void viewCourses()
{
    if(coursecount==0)
    {
        printf("No Courses available\n");
        return;
    }
    printf("\n%-10s %-20s %-10s %-10s %-10s\n","ID","NAME","DURATION","FEES","TEACHER ID");
    for(int i=0;i<coursecount;i++)
    {
    printf("\n%-10d %-20s %-10s %-10d %-10d\n",
        courses[i].course_id,
        courses[i].course_name,
        courses[i].duration,
        courses[i].fees,
        courses[i].teacher_id);
    }
}


void searchCourse()
{
    int pos,id;
    printf("Enter Course Id: ");
    scanf("%d",&id);
    clearInput();
    pos=findCourseIndex(id);
    if(pos==-1)
    {
        printf ("Course does not exists\n");
    }
    else
    {
        printf("\nCourse Id :%d\n",courses[pos].course_id);
        printf("\nCourse Name :%s\n",courses[pos].course_name);
        printf("\nDuration :%s\n",courses[pos].duration);
        printf("\nFees :%d\n",courses[pos].fees);
        printf("\nTeacher Id :%d\n",courses[pos].teacher_id);
    }
}


void UpdateCourse(struct Employee *e,int count)
{
    int id,pos,choice;
    printf("Enter Course Id to update: ");
    scanf("%d",&id);
    clearInput();
    pos=findCourseIndex(id);
    if(pos==-1)
    {
        printf("No courses to Update, Please Add a Course first\n");
        return;
    }
   do 
   {
    printf("\n========== UPDATE COURSE ===========\n");
    printf("1.Course Name\n2.Course Duration\n3.Course Fees\n4.Teacher ID\n0.Exit\n");
    printf("Enter your choice: ");
    scanf("%d",&choice);
    clearInput();
    switch(choice)
    {
        case 1:
        printf("Enter new Course Name: ");
        readLine(courses[pos].course_name,sizeof(courses[pos].course_name));
        break;
        case 2:
        printf("Enter new Duration: ");
        readLine(courses[pos].duration,sizeof(courses[pos].duration));
        break;
        case 3:
        printf("Enter Fees: ");
        scanf("%d",&courses[pos].fees);
        clearInput();
        break;
        case 4:
        {   
            int newTeacherid;
            printf("Enter New Teacher Id: ");
            scanf("%d",&newTeacherid);
            clearInput();
            if(teacherExists(e,count,newTeacherid))
            {
                courses[pos].teacher_id=newTeacherid;
                printf("Teacher Id Updated Successfully\n");
            }
            else{
                printf("Teacher Id does not esists");
            }
        }
        break;
        case 0:
        printf("Update Completed Successfully\n");
        break;
        default:
        printf("Invalid Choice");
        }
      }
     while(choice!=0);
   printf("Course Updated Successfully\n");
}


void DeleteCourse()
{
    int id,pos;
    printf("Enter respective Course id to delete: ");
    scanf("%d",&id);
    clearInput();
    pos=findCourseIndex(id);
    if(pos==-1)
    {
        printf("No Courses Availabe\n");
        return;
    }
    for(int i=pos;i<coursecount-1;i++)
    {
        courses[i]=courses[i+1];
        
    }
    coursecount--;
    printf("Course Deleted Successfully\n");       
}


void courseMenu(struct Employee *e,int count)
{
    int choice;

    printf("\n===== COURSE SERVICES =====\n");
    do
    {
    printf("1.Add Courses\n2.View all Course\n3.Search Course\n4.Update Course\n5.Delete Course\n0.Exit\n");
    printf("Enter your choice: ");
    scanf("%d",&choice);
    clearInput();
    switch(choice)
    {
        case 1:
        AddCourse(e, count);
        break;
        case 2:
        viewCourses();
        break;
        case 3:
        searchCourse();
        break;
        case 4:
        UpdateCourse(e, count);
        break;
        case 5:
        DeleteCourse();
        break;
        case 0:
        printf("Returning to Main Menu");
        break;
        default:
        printf("Invalid choice\n");

    }
    }
    while(choice!=0);
}
int main()
{
    struct Employee e[3];
    e[0].id=101;
    e[1].id=102;
    e[2].id=103;
    int count =2;
    courseMenu(e,count);
    return 0;
}