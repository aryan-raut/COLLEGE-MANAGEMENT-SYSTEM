College Management System

About the Project

This is a College Management System developed using C programming and MySQL. The main purpose of this project is to manage college records through a simple menu-driven application.

The system allows the user to add, view, search, update and delete records.

Features

The project has three main sections:

1. Employee Management

Add employee details

View all employees

Search employee by ID

Update employee details

Delete employee records

2. Course Management

Add new courses

View all courses

Search course by ID

Update course details

Delete courses

Assign teachers to courses

3. Student Management

Add student details

View all students

Search student by ID

Update student details

Delete student records

Assign students to courses

Technologies Used

C Programming

MySQL

MySQL Connector/C

Visual Studio Code

Git and GitHub

Database

The project uses a MySQL database named college.

It contains three tables:

employee

course

student

These tables are connected using foreign keys.

How to Run the Project

Install MySQL and GCC.

Open MySQL Workbench.

Run the college.sql file to create the database and tables.

Open the project folder in VS Code.

Make sure the database connection details in main.c are correct.

Open the terminal and compile the project using:

gcc main.c -o college.exe -IC:/msys64/ucrt64/include/mariadb -LC:/msys64/ucrt64/lib -lmariadb

Run the program:

./college.exe

Team Members

This project was developed as a team project by six members.

Aryan Raut – Main Management and Integration

Shivratna Gavit– Database Management

Asjad Ansari – Employee Management

Gaurav Yadav – Course Management

Pranav Gorani – Student Management

Shlok Sahu – Testing and Documentation

Conclusion

This project helped us understand how C programming can be connected with MySQL to create a simple database management application. We also learned about CRUD operations, database relationships and working together using GitHub.