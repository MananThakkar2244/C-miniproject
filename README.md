=============================
        <!-- INFO -->
=============================

- This is student room allocation program in an hostel.

- It contains file handling for storing student data like which student is in which room, how many students are there in a room and which student is moving out of hostel or their allocated room. All the Student data will be stored within a file named Student.txt.

- It also contains file handling for storing visitor data like who is visiting which student, to keep a track of visitors I havent implemented the function to remove a visitor. All the Visitor data will be stored within a file names Visitor log book.txt.

========================================
        <!-- Important Points-->
========================================

- There are 100 rooms with 3 maximum students inside it.

- Within the Student.txt file I have formatted the student data in this way:-

NAME                Phone No      AGE RoomNo SEM  Program
TomThakur           1234567890     18   54   5    CSE

- And within the Visitor log book.txt I have formatted the visitor data in this way:-

VisitorName         PhoneNo      RoomNo      StudentName
JosephEnglish       9967799455     54        TomThakur

- IMP, all these are just example data. And if you want to make a table like structure you have to first add a temporary data for student and visitor both and then above it add the header lines given above.

===========================================
        <!-- Code Related Points-->
===========================================

- Since this program was written and developed on a Linux distro, I have used preprocessor directives to make sure that this program can run on any Windows hardware and any Linux distro.

- The preprocessor directives are used in functions like to open the file containing all students info or visitors info and then I have used it for sleep and clear.

- The Windows compilation is untested.

====================================
        <!-- Future Plans-->
====================================

- Once this project is approved by my sir I am planning to add some new quality of life features like:-

    1. Divide the total rooms into gender specific rooms.
    2. Make separate text files for girls and boys rooms.
    3. Better and automatic formatting for all the data files.