#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>

#define MAX_RECORDS 100

MYSQL *conn;

void connectDB()
{
    conn=mysql_init(NULL);
    if(conn==NULL){
        printf("mysql initialization failed\n");
        exit(1);
    }
    if(mysql_real_connect(conn,"127.0.0.1","collegeuser","college123","college",3306,NULL,0)==NULL){
        printf("connection failed:%s\n",mysql_error(conn));
        mysql_close(conn);
        exit(1);
    }

    printf("connected to college database successfully\n");
}



void clearInput(void)
{
    int ch;

    while((ch=getchar())!='\n' && ch!=EOF) {
    }
}


void readLine(char str[], int size)
{
    if (fgets(str, size, stdin)==NULL) {
        str[0]='\0';
        return;
    }

    int len=strlen(str);

    if (len>0 && str[len-1]=='\n') {
        str[len-1]='\0';
    }
    else {
        clearInput();
    }
}   
#include"employee.c"
#include"course.c"
#include"student.c"


int main(void)
{
    int choice;
    connectDB();
    
    count=loadEmployees(e);
    loadCourses();
    loadStudents();




    do {
        
        printf("       COLLEGE MANAGEMENT SYSTEM\n");
        

        printf("\nADMINISTRATION\n");

        printf("1.Employee Services\n");
        printf("2.Course Services\n");
        printf("3.Student Services\n");
        printf("0.Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch(choice){


            case 1:
                employeeMenu();
                break;



            case 2:
                courseMenu(e,count);
                break;


            case 3:
                studentMenu();
                break;

            case 0:
                printf("\nClosing application\n");
                break;
            default:
                printf("\nInvalid choice try again.\n");
        }

    }while(choice!=0);

    mysql_close(conn);

    

    return 0;
}