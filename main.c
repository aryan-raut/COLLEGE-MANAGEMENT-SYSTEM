#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100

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
                courseMenu();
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

    

    return 0;
}