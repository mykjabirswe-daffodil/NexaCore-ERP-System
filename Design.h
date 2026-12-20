#ifndef DESIGN_H
#define DESIGN_H
#include<iostream>
#include<stdlib.h>
//#include<windows.h>
using namespace std;
void textColor(int c)
{
//SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),c);
if(c==10)
{
cout<<"\033[1;32m";
}
else if(c==11)
{
cout<<"\033[1;36m";
}
else if(c==12)
{
cout<<"\033[1;31m";
}
else if(c==13)
{
cout<<"\033[1;35m";
}
else if(c==14)
{
cout<<"\033[1;33m";
}
else if(c==15)
{
    cout<<"\033[1;37m";
}
else
{
cout<<"\033[0m";
}
}
void clearScreen()
{
system("cls");
}
void pauseScreen()
{
cout << "\n";
system("pause");
}
#endif
