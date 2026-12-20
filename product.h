#ifndef PRODUCT_H
#define PRODUCT_H
#include <iostream>
#include <cstring>
#include <stdio.h>
#include "Design.h"
using namespace std;
typedef struct
{
int id;
char name[15];
int price;
int stock;
}Product;
typedef struct
{
    int productId;
    char buyerName[26];
    int rating;
    char comment[100];
}Review;
Product p[100];
int Product_Count=0;
Review r[100];
int Review_Count=0;
void loadProducts()
{
Product p0 = {101,"Mouse",1050,10};
Product p1 = {102,"Monitor",9000,15};
Product p2 = {103,"Earbuds",860,20};
p[0] = p0;
p[1] = p1;
p[2] = p2;
Product_Count = 3;
Review r0 = {101, "Karim",5,"Very smooth mouse for daily usage."};
r[0] = r0;
Review_Count = 1;
}
void addProduct()
{
cout<<"Enter Product ID: ";
cin>>p[Product_Count].id;
cout<<"Enter Name: ";
cin>>p[Product_Count].name;
cout<<"Enter Price: ";
cin>>p[Product_Count].price;
cout<<"Enter Stock: ";
cin>>p[Product_Count].stock;
Product_Count++;
textColor(10);
cout<<"Product is successfully added!\n";
textColor(7);
}
void showProducts()
{
textColor(14);
cout<<"-----PRODUCT LIST-----\n";
cout<<"ID\tName\tPrice\tStock\n";
cout<<"==============================\n";
for (int i=0;i<Product_Count;i++)
{
     textColor(15);
     cout<<p[i].id<<"\t"<<p[i].name<<"\t"<<p[i].price<<"\t"<<p[i].stock<<endl;
}
textColor(7);
}
void searchProduct()
{
int id;
int found=0;
cout<<"Enter Product ID to Search: ";
cin>>id;
for(int i=0;i<Product_Count;i++)
{
if(p[i].id==id)
{
    textColor(10);
    cout<<"----------Founded Product Details!----------\n";
    cout << "Product Name ---> "<<p[i].name<<"\n"<<"Price ---> "<<p[i].price<<"\n"<<"Stock ---> "<<p[i].stock<< endl;
    textColor(7);
    found=1;
    break;
}
}
if(found==0)
{
    textColor(12);
    cout<<"Product is not Found!";
    textColor(7);
}
}
int findProductIndex(int id)
{
for(int i=0;i<Product_Count;i++)
{
if(p[i].id==id)
{
return i;
}
}
return -1;
}
void sortProductsByPrice()
{
int temp;
for(int i=0;i<Product_Count- 1;i++)
{
for (int j=0;j<Product_Count-1-i;j++)
{
if (p[j].price>p[j+1].price)
{
Product temp=p[j];
p[j]=p[j+1];
p[j+1]=temp;
}
}
}
textColor(10);
cout <<"--->Sorted by Price (Low to High)[Ascending Order] \n";
textColor(7);
showProducts();
}
void ProductStock()
{
int id;
cout<<"Enter Product ID: ";
cin>>id;
for(int i=0;i<=Product_Count-1;i++)
{
if(p[i].id==id)
{
    textColor(10);
    cout<<"Product ID-->"<<id<<"\nStock-->"<<p[i].stock<<"\n";
    textColor(7);
    return;
}
}
textColor(12);
cout<<"Product is not Found!\n";
textColor(7);
}
void updateProductStock(int P_Index,int OrderedProductQuantity)
{
if (P_Index>=0&&P_Index<Product_Count)
{
p[P_Index].stock=p[P_Index].stock-OrderedProductQuantity;
}
}
int getProductPrice(int index)
{
return p[index].price;
}

int getProductStock(int index)
{
return p[index].stock;
}
void addReview(const char buyerName[])
{
    int pid,rating;
    showProducts();
    cout<<"Enter Product ID to Review: ";
    cin>>pid;
    if(findProductIndex(pid)==-1)
    {
        textColor(12);
        cout << "Product is not found!\n";
        textColor(7);
        return;
    }
    cout<<"Enter Rating(1 to 5 star): ";
    cin >> rating;
    if(rating<1||rating>5)
    {
        textColor(12);
        cout<<"Rating must be from 1 to 5!\n";
        textColor(7);
        return;
    }
    cout<<"Write Your Feedback: ";
    while(cin.get() != '\n');
    cin.getline(r[Review_Count].comment,100);
    r[Review_Count].productId=pid;
    strcpy(r[Review_Count].buyerName,buyerName);
    r[Review_Count].rating=rating;
    Review_Count++;
    textColor(10);
    cout<<"\nReview is added successfully!\nThank you.\n";
    textColor(7);
}
void showReviews()
{
    int pid,found=0;
    cout<<"Enter Product ID: ";
    cin >> pid;
    cout<<"==========\n";
    for(int i = 0; i < Review_Count; i++)
    {
        if(r[i].productId==pid)
        {
            textColor(14);
            cout<<"Product ID: "<<r[i].productId<<" | Buyer: "<<r[i].buyerName<<" | Rating: "<<r[i].rating<<" out of 5\n";
            textColor(15);
            cout<<"Comment : "<<r[i].comment<<"\n";
            cout<<"==========\n";
            found = 1;
        }
    }
    if(found == 0)
    {
        textColor(12);
        cout<<"No reviews have been found!\n";
        textColor(7);
    }
}
void saveProducts()
{
    FILE *fptr = fopen("Products.txt", "w");
    for(int i = 0; i < Product_Count; i++)
    {
        fprintf(fptr, "%d %s %d %d\n", p[i].id, p[i].name, p[i].price, p[i].stock);
    }
    fclose(fptr);
    textColor(10);
    cout << "| Products saved in Products.txt successfully!\n";
    textColor(7);
}
#endif
