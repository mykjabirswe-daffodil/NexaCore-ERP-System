#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <iostream>
#include <cstring>
#include <stdio.h>
#include "Design.h"
using namespace std;
typedef struct
{
int id;
char name[26];
char password[35];
int OrderedProductQuantity;
char segment[15];
}Customer;
Customer c[100];
int Customer_Count = 0;
int loggedInCustomerId=-1;// -1 means customer did not log in!
char loggedInSegment[15]="Guest";
void loadCustomers()
{
Customer c0={201,"Yasin","YasinCap2003",5,"Seller"};
Customer c1={202,"Karim","KarimStone2005",13,"Buyer"};
Customer c2 = {203,"Admin","Admin123",0,"Admin"};
c[0]=c0;
c[1]=c1;
c[2]=c2;
Customer_Count=3;
}
int findCustomerIndex(int id)
{
for(int i=0;i<Customer_Count;i++)
{
if(c[i].id==id)
{
return i;
}
}
return -1;//customer did not log in!
}
string getLoggedInName()
{
    int index=findCustomerIndex(loggedInCustomerId);
    if(index!=-1)
    {
        return c[index].name;
    }
    return "Guest";
}
void SignUp_Customer()
{
int id;
cout<<"-----NEW MEMBER SIGN UP-----\n";
cout<<"Enter Customer ID: ";
cin>>id;
if(findCustomerIndex(id)!=-1)
{
   textColor(12);
   cout<<"This ID is already registered!Please Login!";
   textColor(7);
   return;
}
c[Customer_Count].id=id;
cout<<"Enter Name: ";
cin>>c[Customer_Count].name;
cout<<"\nCreate Password: ";
cin>>c[Customer_Count].password;
int segChoice;
cout<<"\nSegments:\n";
cout<<"1. Buyer\n";
cout<<"2. Seller\n";
cout<<"3. Admin\n";
cout<<"Preferred Segment: ";
cin>>segChoice;
switch(segChoice)
{
  case 1:strcpy(c[Customer_Count].segment,"Buyer");
         break;
  case 2:strcpy(c[Customer_Count].segment,"Seller");
         break;
  case 3:strcpy(c[Customer_Count].segment, "Admin");
         break;
  default:strcpy(c[Customer_Count].segment,"Buyer");
}
strcpy(loggedInSegment,c[Customer_Count].segment);
c[Customer_Count].OrderedProductQuantity=0;
loggedInCustomerId=c[Customer_Count].id;
textColor(10);
cout<<"Sign Up Successful!\nWelcome,"<<c[Customer_Count].name<<"!\n";
textColor(7);
Customer_Count++;
}
void loginCustomer()
{
int id;
char password[35];
cout<<"-----CUSTOMER LOGIN-----\n";
cout<<"Enter Customer ID: ";
cin>>id;
int C_index=findCustomerIndex(id);
if(C_index==-1)
{
    textColor(12);
    cout<<"Customer ID is not found!Please Sign Up first!\n";
    textColor(7);
    return;
}
cout<<"Enter Password: ";
cin>>password;
if(strcmp(c[C_index].password,password)==0)
{
 loggedInCustomerId=c[C_index].id;
 strcpy(loggedInSegment,c[C_index].segment);
 textColor(10);
 cout<<"Logged in as: "<<loggedInSegment<<"\n";
 cout<<"Welcome back,"<<c[C_index].name<<"!\n";
 textColor(7);
}
else
{
    textColor(12);
    cout<<"Wrong Password!Try again.\n";
    textColor(7);
}
}
void logOutCustomer()
{
if(loggedInCustomerId==-1)
{
strcpy(loggedInSegment,"Guest");
cout<<"No customer is currently logged in.\n";
}
else
{
        loggedInCustomerId=-1;
        strcpy(loggedInSegment, "Guest");
        textColor(10);
        cout<<"Logged out successfully!\n";
        textColor(7);
}
}
void showCustomers()
{
    textColor(14);
    cout<<"-----Registered Customer List-----\n";
    cout<<"ID\tName\tOrderedProductQuantity\tSegment\n";
    cout<<"================================================\n";
    for(int i=0;i<Customer_Count;i++)
    {
        textColor(15);
        cout<<c[i].id<<"\t"<<c[i].name<<"\t"<<c[i].OrderedProductQuantity<<"\t\t\t"<<c[i].segment<<endl;
    }
    textColor(7);
}
void showSellers()
{
    textColor(14);
    cout<<"Seller ID\tName\t\tSegment\n";
    cout<<"==================================================================\n";
    for(int i=0;i<Customer_Count;i++)
    {
        if(strcmp(c[i].segment,"Seller")==0)
        {
            textColor(15);
            cout<<c[i].id<<"\t\t"<<c[i].name<<"\t\t"<<c[i].segment<<"\n";
        }
    }
    textColor(7);
}
void findCustomer()
{
int id;
cout<<"Enter Customer ID to Find: ";
cin>>id;
for(int i=0;i<Customer_Count;i++)
{
if(c[i].id==id)
{
    textColor(10);
    cout<<"Found!\nName:"<<c[i].name<<"\n"<<"Ordered Product Quantity:"<<c[i].OrderedProductQuantity<<"\n"<<"Segment:"<<c[i].segment<<endl;
    textColor(7);
    return;
}
}
textColor(12);
cout<<"Customer is not found!\n";
textColor(7);
}
int getLoggedInCustomerId()
{
return loggedInCustomerId;
}
void saveCustomers()
{
FILE*fptr;
fptr=fopen("Customers.txt","w");
for(int i=0;i<Customer_Count;i++)
{
fprintf(fptr,"%d %s %s %d %s\n",c[i].id,c[i].name,c[i].password,c[i].OrderedProductQuantity,c[i].segment);
}
fclose(fptr);
textColor(10);
cout<<"\nCustomers are saved in Customers.txt successfully!\n";
textColor(7);
}
int isSeller()
{
  if (strcmp(loggedInSegment,"Seller")==0)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}
int isBuyer()
{
if(strcmp(loggedInSegment,"Buyer")==0)
{
return 1;
}
else
{
return 0;
}
}
int isAdmin()
{
  if (strcmp(loggedInSegment,"Admin")==0)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}
#endif
