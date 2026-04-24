#include <iostream>
// #include <unistd.h>
#include <iomanip>
#include "classes.hpp"
#include "Colors.hpp"

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
using namespace std;
int main()
{
    int userInput;
    Room r[100];
    Student s;
    Visitor v;
    for (int i = 0; i < 100; i++) // Loop for setting room numbers
    {
        r[i].setRoomno(i + 1);
    }
    do
    {
        cout << BLUE << "What you want to do:-\n"
             << RESET;
        cout << setw(42) << setfill('-') << " " << endl;
        cout << "|  |\t\t\t\t\t|\n";
        cout << "|" << GREEN << "1." << RESET << "|" << GREEN << "\tAllocate a room to student\t" << RESET << "|\t\n";
        cout << "|" << GREEN << "2." << RESET << "|" << GREEN << "\tRemove a student from room\t" << RESET << "|\n";
        cout << "|" << GREEN << "3." << RESET << "|" << GREEN << "\tGet students information\t" << RESET << "|\n";
        cout << "|" << GREEN << "4." << RESET << "|" << GREEN << "\tAdd visitor to log book\t\t" << RESET << "|\n";
        cout << "|" << GREEN << "5." << RESET << "|" << GREEN << "\tGet visitors information\t" << RESET << "|\n";
        cout << "|" << GREEN << "6." << RESET << "|" << GREEN << "\tExit the program\t\t" << RESET << "|\n";
        cout << setw(42) << setfill('-') << " " << endl;
        cout << BLUE << "Enter your choice based on the corresponding number of the option: " << RESET;
        cin >> userInput;
        switch (userInput)
        {
        case 1:
            // Add a student
            s.getStudent();
            r[0].addtoRoom(s, r);
            break;
        case 2:
            // Remove a student
            r[0].removeFromRoom(r);
            break;
        case 3:
        {
            // Get students information
            int stuInfo;
            cout << GREEN << "\n1. You want information of a particular student...??\n"
                 << RESET;
            cout << GREEN << "2. You want information of every student...??\n"
                 << RESET;
            cout << BLUE << "Enter your choice based on the corresponding number of the option: " << RESET;
            cin >> stuInfo;
            switch (stuInfo)
            {
            case 1:
                // Get information for a particular student
                s.findStudent();
                break;
            case 2:
// Get information of every student
// system("xdg-open Student.txt");
#ifdef _WIN32
                system("start Student.txt");
#else
                system("xdg-open Student.txt");
#endif
                break;
            default:
                cout << "Please enter a valid option...\n";
                break;
            }
            break;
        }
        case 4:
            // Add visitor to visitors log book
            v.getVisitor();
            v.addToLog();
            break;
        case 5:
        {
            // Get visitors information
            int visInfo;
            cout << GREEN << "\n1. You want information of a particular visitor...??\n"
                 << RESET;
            cout << GREEN << "2. You want information of every visitor...??\n"
                 << RESET;
            cout << BLUE << "Enter your choice based on the corresponding number of the option: " << RESET;
            cin >> visInfo;
            switch (visInfo)
            {
            case 1:
                v.findVisitor();
                break;

            case 2:
// system("xdg-open 'Visitor log book.txt'");
#ifdef _WIN32
                system("start 'Visitor log book.txt'");
#else
                system("xdg-open 'Visitor log book.txt'");
#endif
                break;

            default:
                cout << "PLease enter a valid option...\n";
            }
            break;
        }
        case 6:
            break;
        default:
            cout << "\nPlease enter a valid option...\n";
            break;
        }
// sleep(10);
// system("clear");
#ifdef _WIN32
        Sleep(10000); // windows uses Sleep with capital S and milliseconds
        system("cls");
#else
        sleep(10);
        system("clear");
#endif
    } while (userInput != 6);
    return 0;
}