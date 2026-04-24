#include <iostream>
#include <cstring>
#include <fstream>
#include <iomanip>
#include "classes.hpp"
#include "Colors.hpp"
using namespace std;

// Definitions for Person class
void Person::getPerson()
{
    cout << "Enter the name(with no space between name and surname, e.g MartinLuther): ";
    cin >> name;
    cout << "Enter the phone number: ";
    cin >> phoneNo;
}

void Person::putPerson()
{
    cout << "Name: " << name << endl;
    cout << "Phone number: " << phoneNo << endl;
}

// Definitions for Student class
void Student::getStudent()
{
    getPerson();
    cout << "Enter the age of the student: ";
    cin >> age;
    cout << "Enter the program in which student studies: ";
    cin >> program;
    cout << "Enter the semester in which student studies: ";
    cin >> sem;
    cout << "Enter the allocated room number for the student: ";
    cin >> room;
}

void Student::putStudent()
{
    putPerson();
    cout << "Age of the student: " << age << endl;
    cout << "Program of the student: " << program << endl;
    cout << "Current semester of the student: " << sem << endl;
    cout << "Allocated room number of the student: " << room << endl
         << endl;
}

void Student::findStudent()
{
    int searchRoom, tempRoom, tempAge, tempSem, studentFound = 0;
    char tempStudent[30], tempProgram[30], tempName[30];
    long long int tempPhone;
    cout << "Enter the students' information you want to search:-\n";
    cout << "Enter the room number: ";
    cin >> searchRoom;
    cout << "Enter the student name: ";
    cin >> tempStudent;
    cout << endl;
    ifstream stulog("Student.txt");
    if (!stulog)
    {
        cout << RED << "Error: Unable to open files...\n"
             << RESET;
        return;
    }
    stulog.ignore(1000, '\n');
    while (stulog >> tempName >> tempPhone >> tempAge >> tempRoom >> tempSem >> tempProgram)
    {
        if (strcmp(tempStudent, tempName) == 0 && searchRoom == tempRoom)
        {
            studentFound = 1;
            strcpy(name, tempName);
            phoneNo = tempPhone;
            room = tempRoom;
            age = tempAge;
            sem = tempSem;
            strcpy(program, tempProgram);
            putStudent();
        }
    }
    stulog.close();
    if (studentFound == 0)
    {
        cout << RED << "Error: Student not found...\n"
             << RESET;
    }
}

// Definitions for Visitor class
void Visitor::getVisitor()
{
    getPerson();
    cout << "Enter the room number which the visitor is visiting: ";
    cin >> visitRoom;
    cout << "Enter the students' name to which the visitor is visiting: ";
    cin >> visitStudent;
    cout << GREEN << "Visitor added\n"
         << RESET;
}

void Visitor::putVisitor()
{
    putPerson();
    cout << "Visiting room number: " << visitRoom << endl;
    cout << "Visiting student name: " << visitStudent << endl
         << endl;
}

void Visitor::addToLog() // This will add the visitors info to the visitors log file
{
    ofstream log("Visitor log book.txt", ios::app);
    if (log.is_open())
    {
        log << setw(20) << left << name
            << setw(15) << phoneNo
            << setw(10) << visitRoom
            << setw(20) << visitStudent << endl;
        log.close();
    }
}

void Visitor::findVisitor() // This will find the wanted visitor
{
    cout << "Enter the information of the visitor you want to search:-\n";
    cout << "Room number: ";
    cin >> visitRoom;
    cout << "Student name: ";
    cin >> visitStudent;
    cout << endl;
    char tempVisitStudent[30], tempName[30];
    int tempVisitRoom, visitorFound = 0;
    long long int tempPhone;
    ifstream log("Visitor log book.txt");
    if (!log)
    {
        cout << RED << "File not found...\n"
             << RESET;
        return;
    }
    log.ignore(1000, '\n');
    while (log >> tempName >> tempPhone >> tempVisitRoom >> tempVisitStudent)
    {
        if (strcmp(tempVisitStudent, visitStudent) == 0 && tempVisitRoom == visitRoom)
        {
            visitorFound = 1;
            strcpy(name, tempName);
            phoneNo = tempPhone;
            visitRoom = tempVisitRoom;
            strcpy(visitStudent, tempVisitStudent);
            putVisitor();
        }
    }
    log.close();
    if (visitorFound == 0)
    {
        cout << RED << "Error: Visitor not found...\n"
             << RESET;
    }
}

// Definitions for Room class
void Room::setRoomno(int i)
{
    roomNo = i;
}

int Room::roomSpace() // This will check whether the room has enough space to add a student (maximum 3 per room)
{
    if (count < 3)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int Room::checktotalRoom(Student s) // This will check if entered exists or not (maximum room 100)
{
    if (s.getRoom() > 100 || s.getRoom() < 1)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

void Room::addtoRoom(Student s, Room r[100]) // This function will allocate the student to a selected room
{
    if (checktotalRoom(s) == 0)
    {
        cout << RED << "This room does not exist..." << RESET;
        return;
    }
    for (int i = 0; i < 100; i++)
    {
        if (r[i].roomNo != s.getRoom())
        {
            continue;
        }
        if (!r[i].roomSpace())
        {
            cout << RED << "This room is full...\n\n\n"
                 << RESET;
            continue;
        }
        ofstream myfile("Student.txt", ios::app);
        if (myfile.is_open())
        {
            myfile << setw(20) << left << s.getName()
                   << setw(15) << s.getPhone()
                   << setw(5) << s.getAge()
                   << setw(5) << s.getRoom()
                   << setw(5) << s.getSem()
                   << setw(10) << s.getProgram() << endl;
            myfile.close();
        }
        r[i].s[r[i].count] = s;
        r[i].count++;
        cout << GREEN << "Room allocated...\n\n\n"
             << RESET;
    }
}

void Room::removeFromRoom(Room r[100])
{
    char stuName[30];
    long long int stuPhone;
    int stuRoom, stuFound = 0;
    cout << GREEN << "---ENTER THE DETAILS OF STUDENT TO REMOVE---\n"
         << RESET;
    cout << "Enter the Name: ";
    cin >> stuName;
    cout << "Enter the phone number: ";
    cin >> stuPhone;
    cout << "Enter the room number: ";
    cin >> stuRoom;
    if (stuRoom < 1 || stuRoom > 100)
    {
        cout << RED << "Room not found...\n"
             << RESET;
        return;
    }
    ifstream findStu("Student.txt", ios::in);
    ofstream removeStu("tempStu.txt", ios::out);
    char tempName[30], tempProgram[30];
    long long int tempPhone;
    int tempAge, tempRoom, tempSem;
    if (!findStu || !removeStu)
    {
        cout << RED << "Error: Unable to open the file...\n"
             << RESET;
        return;
    }
    findStu.ignore(1000, '\n');
    removeStu << setw(20) << left << "NAME" << setw(15) << "Phone No" << setw(5) << "AGE" << setw(5) << "RoomNo" << setw(5) << "SEM" << setw(10) << "Program" << endl;
    while (findStu >> tempName >> tempPhone >> tempAge >> tempRoom >> tempSem >> tempProgram)
    {
        if (strcmp(tempName, stuName) == 0 && tempPhone == stuPhone && tempRoom == stuRoom)
        {
            stuFound = 1;
            continue;
        }
        removeStu << setw(20) << left << tempName
                  << setw(15) << tempPhone
                  << setw(5) << tempAge
                  << setw(5) << tempRoom
                  << setw(5) << tempSem
                  << setw(10) << tempProgram << endl;
    }
    findStu.close();
    removeStu.close();
    remove("Student.txt");
    rename("tempStu.txt", "Student.txt");
    if (stuFound == 1)
    {
        if (r[stuRoom - 1].count > 0)
        {
            r[stuRoom - 1].count--;
        }
        cout << GREEN << "Student removed from room...\n"
             << RESET;
    }
    else
    {
        cout << RED << "Student not found...\n"
             << RESET;
    }
}