#ifndef AI_H
#define AI_H
#include <iostream>
#include "Design.h"
#include "product.h"
#include "customer.h"
#include "transactions.h"
using namespace std;
void AIAssistant()
{
int AIChoice;
do
{
clearScreen();
textColor(13);
cout<<"-----NexaCore AI Assistant-----\n";
textColor(11);
cout<<"Hello! Active Segment: "<<loggedInSegment<<"\n";
textColor(7);
cout<<"--------------------------------------\n";
cout<<"1.Check Low Stock Products\n";
cout<<"2.Find Cheapest & Costliest Product\n";
cout<<"3.10% Discount Guide (For Buyers)\n";
cout<<"4.Total Sales Report (For Sellers)\n";
cout<<"5.Back to Main Menu\n";
cout<<"--------------------------------------\n";
cout<<"Ask AI(Enter 1-5): ";
cin>>AIChoice;
clearScreen();
textColor(13);
cout<<"AI's Answer:-\n";
textColor(7);
if(AIChoice==1)
{
int foundLow=0;
for(int i=0;i<Product_Count;i++)
{
if(p[i].stock<=2)
{
textColor(12);
cout<<"[Low Stock]\n"<<"Name of the Product- "<<p[i].name<<"\n"<<"Quantity in stock- "<<p[i].stock<<" left!\n";
foundLow = 1;
}
}
if(foundLow==0)
{
textColor(10);
cout<<"We have enough stock of the stored products!\n";
}
textColor(7);
pauseScreen();
}
else if(AIChoice==2)
{
int mincostproductIndex=0,maxcostproductIndex=0;
for(int i=1;i<Product_Count;i++)
{
if(p[i].price<p[mincostproductIndex].price)
{
mincostproductIndex=i;
}
if(p[i].price>p[maxcostproductIndex].price)
{
maxcostproductIndex = i;
}
}
textColor(10);
cout<<"Cheapest Product: "<<p[mincostproductIndex].name<<"\n"<<p[mincostproductIndex].price<<" BDT!\n";
textColor(12);
cout<<"Costliest Product: "<<p[maxcostproductIndex].name<<"\n"<<p[maxcostproductIndex].price<<" BDT!\n";
textColor(7);
pauseScreen();
}
else if(AIChoice==3)
{
textColor(11);
cout<<"Discount offer--->Buy 5000 BDT or more in one order to get 10% OFF!\n";
textColor(7);
for(int i=0;i<Product_Count;i++)
{
int quantity=(5000/p[i].price)+1;
cout<<"Suggestion ---> Buy "<<quantity<<" pieces of "<<p[i].name<<" to get 10% discount.\n";
}
pauseScreen();
}
else if(AIChoice==4)
{
if(isSeller()==1||isAdmin()==1)
{
int totalSalesamount=0;
for(int i=0;i<Transaction_Count;i++)
{
totalSalesamount=totalSalesamount+t[i].TotalAmount;
}
textColor(10);
cout<<"Total Orders: "<<Transaction_Count<<"\n";
cout<<"Total Revenue: "<<totalSalesamount<<" BDT\n";
}
else
{
textColor(12);
cout << "Sorry!Buys are not allowed.Only Sellers and Admins can see Total Sales Report.\n";
}
textColor(7);
pauseScreen();
}
}while(AIChoice!=5);
}
#endif
