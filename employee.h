#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#include <iostream>
#include <cstring>
#include <stdio.h>
#include "Design.h"
using namespace std;
typedef struct
{
int id;
char name[25];
char role[15];
int salary;
}Employee;
Employee e[100];
int Employee_Count=0;
void loadEmployees()
{
Employee e0={301,"Jabir","Manager",40000};
Employee e1={302,"Aljina","Support",33000};
Employee e2={303,"Razin","Courier",20000};
e[0]=e0;
e[1]=e1;
e[2]=e2;
Employee_Count=3;
}
void addEmployee()
{
cout<<"Enter Employee ID: ";
cin>>e[Employee_Count].id;
cout<<"Enter Name: ";
cin>>e[Employee_Count].name;
int Segment;
cout << "Select Segment:\n";
cout << "1.Manager\n";
cout << "2.Courier\n";
cout << "3.Support\n";
cout << "Choose Role: ";
cin >> Segment;
switch (Segment)
{
case 1:strcpy(e[Employee_Count].role,"Manager");
break;
case 2:strcpy(e[Employee_Count].role,"Courier");
break;
case 3:strcpy(e[Employee_Count].role,"Support");
break;
default:cout<<"Invalid Selected Segment";
}
cout<<"Enter Salary: ";
cin>>e[Employee_Count].salary;
Employee_Count++;
textColor(10);
cout<<"\nEmployee is added successfully!\n";
textColor(7);
}
void showEmployees()
{
cout<<"-----EMPLOYEE LIST-----\n";
textColor(14);
cout<<"ID\tName\tRole\tSalary\n";
cout<<"=================================================================\n";
for(int i=0;i<Employee_Count;i++)
{
    textColor(15);
    cout<<e[i].id<<"\t"<<e[i].name<<"\t"<<e[i].role<<"\t"<<e[i].salary<<endl;
}
textColor(7);
}
void findEmployee()
{
int id;
cout<<"Enter Employee ID to Find: ";
cin>>id;
for(int i=0;i<Employee_Count;i++)
{
if(e[i].id==id)
{
    textColor(10);
    cout<<"Found!\nName:"<<e[i].name<<"\nRole:"<<e[i].role<<"\nSalary:" <<e[i].salary<<endl;
    textColor(7);
    return;
}
}
textColor(12);
cout<<"Employee is not found!";
textColor(7);
}
void showHelpline()
{
    textColor(10);
    cout<<"Helpline Phone: +8801635047833 (9 AM - 9 PM)\n";
    textColor(15);
    cout<<"Support Email: support@nexacore-erp.com\n";
    cout<<"========================================\n";
    textColor(14);
    cout<<"Contact People:\n";
    for(int i=0;i<Employee_Count;i++)
    {
        textColor(15);
        cout<<"--->"<<e[i].name<<"("<<e[i].role<<"),ID: "<<e[i].id<<"\n";
    }
    cout<<"========================================\n";
    int ask;
    cout<<"Want to send a helpline message?\n 1=Yes\n 0=No\nSelect Choice: ";
    cin>>ask;
    if(ask==1)
    {
        char msg[100];
        cout<<"\nEnter your message: ";
        while(cin.get() != '\n');
        cin.getline(msg,100);
        textColor(10);
        cout << "Message received---->[ "<< msg <<" ]\n";
        cout << "Support team will contact you soon.\n";
        textColor(7);
    }
}
void saveEmployees()
{
FILE*fptr;
fptr=fopen("Employees.txt","w");
for(int i=0;i<Employee_Count;i++)
{
fprintf(fptr,"%d %s %s %d\n",e[i].id,e[i].name,e[i].role,e[i].salary);
}
fclose(fptr);
textColor(10);
cout<<"Employees are saved in Employees.txt File successfully!";
textColor(7);
}
#endif
