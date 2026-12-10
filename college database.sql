CREATE USER IF NOT EXISTS 'collegeuser'@'localhost' IDENTIFIED BY 'college123';
CREATE USER IF NOT EXISTS 'collegeuser'@'127.0.0.1' IDENTIFIED BY 'college123';

GRANT ALL PRIVILEGES ON college.* TO 'collegeuser'@'localhost';
GRANT ALL PRIVILEGES ON college.* TO 'collegeuser'@'127.0.0.1';

FLUSH PRIVILEGES;