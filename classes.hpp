#ifndef CLASSES_HPP
#define CLASSES_HPP

class Person
{
protected:
    char name[30];
    long long int phoneNo;

public:
    void getPerson();
    void putPerson();
    long long int getPhone()
    {
        return phoneNo;
    }
    char *getName()
    {
        return name;
    }
};

class Student : public Person
{
protected:
    int age, sem, room;
    char program[30];

public:
    void getStudent();
    void putStudent();
    void findStudent();
    int getAge()
    {
        return age;
    }
    int getRoom()
    {
        return room;
    }
    int getSem()
    {
        return sem;
    }
    char *getProgram()
    {
        return program;
    }
};

class Visitor : public Person
{
protected:
    int visitRoom;
    char visitStudent[30];

public:
    void getVisitor();
    void putVisitor();
    void addToLog();
    void findVisitor();
};

class Room
{
private:
    Student s[3];
    int count = 0, roomNo;

public:
    void setRoomno(int i);
    int roomSpace();
    int checktotalRoom(Student s);
    void addtoRoom(Student s, Room r[100]);
    void removeFromRoom(Room r[100]);
};
#endif