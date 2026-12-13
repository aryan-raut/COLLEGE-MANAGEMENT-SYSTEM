CREATE DATABASE IF NOT EXISTS college;
USE college;

-- EMPLOYEE TABLE
CREATE TABLE IF NOT EXISTS employee (
    id INT PRIMARY KEY,
    name VARCHAR(39) NOT NULL,
    dept_id INT,
    dept_name VARCHAR(19),
    post VARCHAR(24),
    salary INT,
    address VARCHAR(99),
    age INT,
    phone VARCHAR(14)
) ENGINE=InnoDB;


-- COURSE TABLE
CREATE TABLE IF NOT EXISTS course (
    course_id INT PRIMARY KEY,
    course_name VARCHAR(49) NOT NULL,
    duration VARCHAR(19),
    fees INT,
    teacher_id INT,
    FOREIGN KEY (teacher_id) REFERENCES employee(id)
        ON UPDATE CASCADE
        ON DELETE RESTRICT
) ENGINE=InnoDB;


-- STUDENT TABLE
CREATE TABLE IF NOT EXISTS student (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    phone VARCHAR(14),
    `year` INT,
    course_id INT,
    FOREIGN KEY (course_id) REFERENCES course(course_id)
        ON UPDATE CASCADE
        ON DELETE RESTRICT
) ENGINE=InnoDB;


-- DATABASE USER
CREATE USER IF NOT EXISTS 'collegeuser'@'localhost'
IDENTIFIED BY 'college123';

CREATE USER IF NOT EXISTS 'collegeuser'@'127.0.0.1'
IDENTIFIED BY 'college123';

GRANT ALL PRIVILEGES ON college.*
TO 'collegeuser'@'localhost';

GRANT ALL PRIVILEGES ON college.*
TO 'collegeuser'@'127.0.0.1';

FLUSH PRIVILEGES;