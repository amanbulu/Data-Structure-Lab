//LAB 7

//ADIB ASHMAN BIN HAMIDI A25CS0172
//MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092

// Program 2.32
// studentPtr.cpp
// pointer to object

#include <iostream>
#include <string>
using namespace std;

class Student
{
private:
    string studentName;
    unsigned long metricNo;

public:
    Student(string na, unsigned long no)
    {
        metricNo = no;
        studentName = na;
    }

    void print()
    {
        cout << "\nStudent's Name: " << studentName;
        cout << "\nStudent's Metric Number: " << metricNo;
    }
};

void main()
{
    Student student1("Ahmad", 123123);
    Student student2("Abdullah", 234234);

    cout << "\nAddress of the object";
    cout << "\nAddress of student1: " << &student1
         << "\nAddress of student2: " << &student2; 

    Student *ptr;
    cout << "\n\nValue of the pointer ";
    ptr = &student1; 
    cout << "\nValue of pointer student1: " << ptr;
    ptr->print();

ptr = &student2;
    cout << "\nValue of pointer student2: " << ptr;
    ptr->print();

    Student *ptr2 = new Student("Ahmad", 123123);
    ptr2->print();
    delete ptr2;

    ptr2 = new Student("Abdullah", 234234);
    ptr2->print();
    delete ptr2;

    return 0;
}