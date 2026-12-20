#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <iostream>
#include <stdio.h>
#include <cstring>
#include "product.h"
#include "customer.h"
#include "Design.h"
using namespace std;
typedef struct
{
int Transaction_Id;
int Customer_Id;
int Product_Id;
int OrderedProductQuantity;
int TotalAmount;
char deliveryStatus[20];
}Transaction;
typedef struct
{
    int productId;
    char name[20];
    int price;
    int quantity;
} CartItem;
Transaction t[50];
int Transaction_Count = 0;
int nextTransactionId = 1;
int stack[50], top = -1;//FIFO
CartItem cart[50];
int Cart_Count = 0;
void loadTransactions()
{
    Transaction t0 = {1, 202, 102, 1, 8100, "Shipped"};
    Transaction t1 = {2, 202, 101, 2, 2100, "Delivered"};
    t[0] = t0;
    t[1] = t1;
    Transaction_Count = 2;
    nextTransactionId = 3;
}
void showMyOrders(int customerId)
{
    int found = 0;
    textColor(14);
    cout << "OrderID\t\tProdID\t\tQuantity\tTotal\tDeliveryStatus\n";
    cout<<"========================================================================\n";
    for(int i = 0; i < Transaction_Count; i++)
    {
        if(t[i].Customer_Id == customerId)
        {
            textColor(15);
            cout<< t[i].Transaction_Id << "\t\t"<< t[i].Product_Id << "\t\t" << t[i].OrderedProductQuantity << "\t\t"<< t[i].TotalAmount << "\t\t" << t[i].deliveryStatus << "\n";
            found = 1;
        }
    }
    if(found == 0)
    {
        textColor(12);
        cout << "You have not placed any orders yet!\n";
    }
    textColor(7);
}
void makeOrder()
{
int Customer_Id,Product_Id,OrderedProductQuantity;
cout<<"-----NEW ORDER-----\n";
int loggedId=getLoggedInCustomerId();
if(loggedId!=-1)
{
Customer_Id=loggedId;
cout<<"Ordering as Logged-in Customer ID: "<<Customer_Id<<endl;
}
else
{
cout<<"Enter Customer ID: ";
cin>>Customer_Id;
}
int C_Index=findCustomerIndex(Customer_Id);
if(C_Index==-1)
{
    textColor(12);
    cout<<"Customer is not Found!Please Sign Up first.\n";
    textColor(7);
    return;
}
cout<<"Enter Product ID: ";
cin>>Product_Id;
int P_Index=findProductIndex(Product_Id);
if(P_Index==-1)
{
    textColor(12);
    cout<<"Product is not Found!\n";
    textColor(7);
    return;
}
cout<<"Enter Quantity: ";
cin>>OrderedProductQuantity;
if(OrderedProductQuantity<=0||OrderedProductQuantity>getProductStock(P_Index))
{
    textColor(12);
    cout<<"Invalid Quantity or Out of Stock!\n";
    textColor(7);
    return;
}
float TotalAmount=(float)getProductPrice(P_Index)*OrderedProductQuantity;//Explicit type casting
if(TotalAmount>=5000) //10% discount if total >= 5000
{
    TotalAmount=TotalAmount-(TotalAmount*0.10);
    textColor(10);
    cout<<"10% Discount has been Applied!\n";
    textColor(7);
}
updateProductStock(P_Index,OrderedProductQuantity);
c[C_Index].OrderedProductQuantity+=OrderedProductQuantity;
t[Transaction_Count].Transaction_Id=nextTransactionId++;
t[Transaction_Count].Customer_Id=Customer_Id;
t[Transaction_Count].Product_Id=Product_Id;
t[Transaction_Count].OrderedProductQuantity=OrderedProductQuantity;
t[Transaction_Count].TotalAmount=TotalAmount;
strcpy(t[Transaction_Count].deliveryStatus, "Processing");
stack[++top]=Transaction_Count;//stack push
FILE *fptr;
fptr=fopen("Transactions.txt","a");
fprintf(fptr,"Order No. %d CustomerID-->%d ProdctID-->%d Quantity:%d Total Amount:%.2f  Status:%s\n",t[Transaction_Count].Transaction_Id,Customer_Id,Product_Id,OrderedProductQuantity,TotalAmount,t[Transaction_Count].deliveryStatus);
fclose(fptr);
textColor(10);
cout<<"Ordered Successfully! Invoice No. ---> " <<t[Transaction_Count].Transaction_Id<<"\n\n\n | Net Bill: "<<TotalAmount<<" BDT\n";
textColor(7);
Transaction_Count++;
}
void addToCart()
{
    int pid,qty;
    showProducts();
    cout<<"====================================\n";
    cout<<"Enter Product ID to Add to Cart: ";
    cin>>pid;
    int pIndex=findProductIndex(pid);
    if(pIndex==-1)
    {
        textColor(12);
        cout<<"Product is not found!\n";
        textColor(7);
        return;
    }
    cout<<"Enter Quantity: ";
    cin>>qty;
    if(qty <= 0||qty>getProductStock(pIndex))
    {
        textColor(12);
        cout<<"Invalid quantity [out of stock]!\n";
        textColor(7);
        return;
    }
    cart[Cart_Count].productId = p[pIndex].id;
    strcpy(cart[Cart_Count].name,p[pIndex].name);
    cart[Cart_Count].price=p[pIndex].price;
    cart[Cart_Count].quantity=qty;
    Cart_Count++;
    textColor(10);
    cout<<"This product is Added to Cart successfully!\n";
    textColor(7);
}
void viewCart()
{
    if(Cart_Count==0)
    {
        textColor(14);
        cout<<"Your Cart is empty!\n";
        textColor(7);
        return;
    }
    int total=0;
    textColor(14);
    cout<<"ID\tName\t\tQuantity\tPrice\tSubtotal\n";
    cout<<"===============================================================\n";
    for(int i=0;i<Cart_Count;i++)
    {
        int sub=cart[i].price*cart[i].quantity;
        total+=sub;
        textColor(15);
        cout<<cart[i].productId<<"\t"<<cart[i].name<<"\t\t"<<cart[i].quantity<<"\t\t"<<cart[i].price<<"\t"<<sub<<"\n";
    }
    cout<<"================================================================\n";
    textColor(10);
    cout<<"Total Cart Value:"<<total<<" BDT\n";
    textColor(7);
    int ch;
    cout<<"1.Checkout Cart\n2.Clear Cart\n0.Back\nChoose among them --> ";
    cin>>ch;
    if(ch==2)
    {
        Cart_Count = 0;
        cout<<"Cart has been cleared!\n";
    }
    else if(ch==1)
    {
        int cid=getLoggedInCustomerId();
        if(cid==-1)
        {
            cout<<"Enter Registered Customer ID to Checkout: ";
            cin>>cid;
        }
        int cIndex=findCustomerIndex(cid);
        if(cIndex==-1)
        {
            textColor(12);
            cout<<"Please Sign Up/Login first!\n";
            textColor(7);
            return;
        }
        for(int i=0;i<Cart_Count;i++)
        {
            int pIndex=findProductIndex(cart[i].productId);
            if(pIndex!=-1&&cart[i].quantity<=getProductStock(pIndex))
            {
                float amount=(float)cart[i].price*cart[i].quantity;
                if(total >= 5000)
                {
                    amount=amount-(amount*0.10);//10% discount
                }
                updateProductStock(pIndex,cart[i].quantity);
                c[cIndex].OrderedProductQuantity+=cart[i].quantity;
                t[Transaction_Count].Transaction_Id = nextTransactionId++;
                t[Transaction_Count].Customer_Id = cid;
                t[Transaction_Count].Product_Id = cart[i].productId;
                t[Transaction_Count].OrderedProductQuantity = cart[i].quantity;
                t[Transaction_Count].TotalAmount = (int)amount;
                strcpy(t[Transaction_Count].deliveryStatus,"Processing");
                Transaction_Count++;
            }
        }
        Cart_Count = 0;
        textColor(10);
        cout<<"Cart Checked Out! \n Delivery Status: Processing.\n";
        textColor(7);
    }
}
void showOrders()
{
cout<<"-----ORDER HISTORY-----\n";
textColor(14);
cout<<"OrderID\tCustomerID\tProductID\tOrderedProductQuantity\tTotalAmount\tDeliveryStatus\n";
cout<<"==================================================================================================\n";
for(int i=0;i<Transaction_Count;i++)
{
     textColor(15);
     cout<<t[i].Transaction_Id<<"\t\t"<<t[i].Customer_Id<<"\t\t"<< t[i].Product_Id<<"\t\t"<<t[i].OrderedProductQuantity<<"\t\t"<<t[i].TotalAmount<<"\t\t\t"<<t[i].deliveryStatus<<endl;
}
textColor(7);
}
void updateDeliveryStatus()
{
    int tid,status;
    showOrders();
    cout<<"==============================================\n";
    cout<<"Enter Order ID to update: ";
    cin>>tid;
    for(int i = 0; i < Transaction_Count; i++)
    {
        if(t[i].Transaction_Id == tid)
        {
            cout << "1.Processing\n2.Shipped\n3.Out for Delivery\n4.Delivered\n";
            cout << "Select Status: ";
            cin >> status;
            if(status == 1)
            {
                strcpy(t[i].deliveryStatus, "Processing");
            }
            else if(status == 2)
            {
                strcpy(t[i].deliveryStatus, "Shipped");
            }
            else if(status == 3)
            {
                strcpy(t[i].deliveryStatus, "Out for Delivery");
            }
            else if(status == 4)
            {
                strcpy(t[i].deliveryStatus, "Delivered");
            }
            textColor(10);
            cout << "Updated to: " << t[i].deliveryStatus << "\n";
            textColor(7);
            return;
        }
    }
    textColor(12);
    cout << "Order ID is not found!\n";
    textColor(7);
}
void trackDeliveryStatus()
{
    int tid, found = 0;
    cout << "Enter Order ID to Track: ";
    cin >> tid;
    for(int i = 0; i < Transaction_Count; i++)
    {
        if(t[i].Transaction_Id == tid)
        {
            textColor(10);
            cout << "Transaction ID-->" << t[i].Transaction_Id << " | Product ID: " << t[i].Product_Id
                 << " | Status: " << t[i].deliveryStatus << "\n";
            textColor(7);
            found = 1;
            break;
        }
    }
    if(found == 0)
    {
        textColor(12);
        cout << "Order is not found!\n";
        textColor(7);
    }
}
void sellerDashboard()
{
    int SellerChoice;
    do
    {
        clearScreen();
        textColor(14);
        cout<<"-------SELLER DASHBOARD & PRODUCT MANAGEMENT-------\n";
        textColor(7);
        cout << "1. Show Products Table\n";
        cout << "2. Add Product\n";
        cout << "3. Show All Customers Table\n";
        cout << "4. Find Customer\n";
        cout << "5. Show All Orders Table\n";
        cout << "6. Update Product Delivery Status\n";
        cout << "7. Back to Main Menu\n";
        cout<<"----------------------------------------------------\n";
        cout << "Enter Seller Choice: ";
        cin >> SellerChoice;
        clearScreen();
        switch(SellerChoice)
        {
            case 1: cout<<"SELLER :: PRODUCT LIST\n";
                    cout<<"========================\n";
                    showProducts();
                    pauseScreen();
                    break;
            case 2: cout<<"SELLER :: ADD PRODUCT\n";
                    cout<<"========================\n";
                    addProduct();
                    pauseScreen();
                    break;
            case 3: cout<<"SELLER :: CUSTOMER LIST\n";
                    cout<<"========================\n";
                    showCustomers();
                    pauseScreen();
                    break;
            case 4: cout<<"SELLER :: FIND CUSTOMER\n";
                    cout<<"========================\n";
                    findCustomer();
                    pauseScreen();
                    break;
            case 5: cout<<"SELLER :: ORDER HISTORY\n";
                    cout<<"========================\n";
                    showOrders();
                    pauseScreen();
                    break;
            case 6: cout<<"SELLER :: DELIVERY STATUS\n";
                    cout<<"==========================\n";
                    updateDeliveryStatus();
                    pauseScreen();
                    break;
        }
    } while(SellerChoice != 7);
}
#endif
