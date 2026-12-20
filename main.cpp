#include <iostream>
#include "product.h"
#include "customer.h"
#include "employee.h"
#include "Transactions.h"
#include "Design.h"
#include "AI.h"
using namespace std;
int main()
{
loadProducts();
loadCustomers();
loadEmployees();
int choice;
do
{
clearScreen();
textColor(11);
cout<<"-----NexaCore ERP System-----\n";
if(getLoggedInCustomerId()!=-1)
{
textColor(10);
cout<<"Name: "<<getLoggedInName()<<" | Logged In ID: "<<getLoggedInCustomerId()<<" | Segment: "<<loggedInSegment<<"\n";
}
else
{
textColor(14);
cout<<"Please Login or Sign Up!\n";
}
textColor(11);
cout<<"-------------------------------------\n";
textColor(15);
if(getLoggedInCustomerId() == -1)
        {
            cout << "1.Sign Up (Buyer/Seller/Admin)\n";
            cout << "2.Login\n";
        }
        else
        {
            cout << "3.Logout\n";
        }
cout << "4.Show Products\n";
cout << "5.Search Product\n";
cout << "6.Sort Products by Price\n";
cout << "7.Product Stock Info\n";
cout << "8.Add to Cart\n";
cout << "9.View Cart & Checkout\n";
cout << "10.Track Product Delivery Status\n";
cout << "11.View Buyer Reviews\n";
if(getLoggedInCustomerId() != -1)
        {
            cout << "12.Write Product Review/Feedback\n";
            cout << "13.Make Direct Order\n";
            cout << "14.My Orders\n";
        }
if(isSeller() == 1)
        {
            textColor(11);
            cout << "15.-----Seller Dashboard & Product Management-----\n";
            textColor(7);
        }
if(isAdmin() == 1)
        {
            textColor(14);
            cout << "16.Show All Employees\n";
            cout << "17.Add Employee\n";
            cout << "18.Find Employee\n";
            cout << "19.Show All Sellers\n";
            textColor(7);
        }
 textColor(15);
        cout << "20.Contact Person/Helpline\n";
        textColor(13);
        cout << "21.AI Assistant\n";
        textColor(14);
        cout << "22.Save All & Exit\n";
        cout<<"-------------------------------------\n";
        cout << "Enter your Choice: ";
        cin >> choice;
        clearScreen();
        switch(choice)
        {
            case 1:
                cout<<"CASE 1 :: SIGN UP\n";
                cout<<"==================\n";
                if(getLoggedInCustomerId() == -1)
                {
                    SignUp_Customer();
                }
                else
                {
                    cout << "Already logged in! Logout first.\n";
                }
                textColor(14);
                cout<<"==================\n";
                textColor(7);
                pauseScreen();
                break;
            case 2:
                cout<<"CASE 2 :: LOGIN\n";
                cout<<"==================\n";
                if(getLoggedInCustomerId() == -1)
                {
                    loginCustomer();
                }
                else
                {
                    cout << "Already logged in! Logout first.\n";
                }
                textColor(14);
                cout<<"==================\n";
                textColor(7);
                pauseScreen();
                break;
            case 3:
                cout<<"CASE 3 :: LOGOUT\n";
                cout<<"==================\n";
                logOutCustomer();
                textColor(14);
                cout<<"==================\n";
                textColor(7);
                pauseScreen();
                break;
            case 4:
                cout<<"CASE 4 :: PRODUCT LIST\n";
                cout<<"=======================\n";
                showProducts();
                textColor(14);
                cout<<"=======================\n";
                textColor(7);
                pauseScreen();
                break;
            case 5:
                cout<<"CASE 5 :: SEARCH PRODUCT\n";
                cout<<"=========================\n";
                searchProduct();
                textColor(14);
                cout<<"=========================\n";
                textColor(7);
                pauseScreen();
                break;
            case 6:
                cout<<"CASE 6 :: SORT BY PRICE(Low to High)[Ascending Order]\n";
                cout<<"=====================================================\n";
                sortProductsByPrice();
                textColor(14);
                cout<<"=====================================================\n";
                textColor(7);
                pauseScreen();
                break;
            case 7:
                cout<<"CASE 7 :: PRODUCT STOCK\n";
                cout<<"========================\n";
                ProductStock();
                textColor(14);
                cout<<"========================\n";
                textColor(7);
                pauseScreen();
                break;
            case 8:
                cout<<"CASE 8 :: ADD TO CART\n";
                cout<<"======================\n";
                addToCart();
                textColor(14);
                cout<<"======================\n";
                textColor(7);
                pauseScreen();
                break;
            case 9:
                cout<<"CASE 9 :: VIEW CART & CHECKOUT\n";
                cout<<"===============================\n";
                viewCart();
                textColor(14);
                cout<<"===============================\n";
                textColor(7);
                pauseScreen();
                break;
            case 10:
                cout<<"CASE 10 :: DELIVERY STATUS TRACKER\n";
                cout<<"===================================\n";
                trackDeliveryStatus();
                textColor(14);
                cout<<"===================================\n";
                textColor(7);
                pauseScreen();
                break;
            case 11:
                cout<<"CASE 11 :: BUYER REVIEWS\n";
                cout<<"=========================\n";
                showReviews();
                textColor(14);
                cout<<"=========================\n";
                textColor(7);
                pauseScreen();
                break;
            case 12:
                cout<<"CASE 12 :: WRITE REVIEW\n";
                cout<<"=========================\n";
                if(getLoggedInCustomerId() != -1)
                {
                    addReview(getLoggedInName().c_str());
                }
                else
                {
                    cout << "Please Login first!\n";
                }
                textColor(14);
                cout<<"=========================\n";
                textColor(7);
                pauseScreen();
                break;
            case 13:
                cout<<"CASE 13 :: MAKE DIRECT ORDER\n";
                cout<<"=============================\n";
                if(getLoggedInCustomerId() != -1)
                {
                    makeOrder();
                }
                else
                {
                    cout << "Please Login first!\n";
                }
                textColor(14);
                cout<<"=============================\n";
                textColor(7);
                pauseScreen();
                break;
            case 14:
                cout<<"CASE 14 :: MY ORDERS\n";
                cout<<"=====================\n";
                if(getLoggedInCustomerId() != -1)
                {
                    showMyOrders(getLoggedInCustomerId());
                }
                else
                {
                    cout << "Please Login first!\n";
                }
                textColor(14);
                cout<<"=====================\n";
                textColor(7);
                pauseScreen();
                break;
            case 15:
                if(isSeller() == 1)
                {
                    sellerDashboard();
                }
                else
                {
                    cout<<"ACCESS DENIED\n";
                    cout<<"==============\n";
                    cout << "Seller only!\n";
                    cout<<"==============\n";
                    pauseScreen();
                }
                break;
            case 16:
                cout<<"CASE 16 :: SHOW ALL EMPLOYEES\n";
                cout<<"===============================\n";
                if(isAdmin() == 1)
                {
                    showEmployees();
                }
                else
                {
                    cout << "Admin only!\n";
                }
                textColor(14);
                cout<<"===============================\n";
                textColor(7);
                pauseScreen();
                break;
            case 17:
                cout<<"CASE 17 :: ADD EMPLOYEE\n";
                cout<<"========================\n";
                if(isAdmin() == 1)
                {
                    addEmployee();
                }
                else
                {
                    cout << "Admin only!\n";
                }
                textColor(14);
                cout<<"========================\n";
                textColor(7);
                pauseScreen();
                break;
            case 18:
                cout<<"CASE 18 :: FIND EMPLOYEE\n";
                cout<<"========================\n";
                if(isAdmin() == 1)
                {
                    findEmployee();
                }
                else
                {
                    cout << "Admin only!\n";
                }
                textColor(14);
                cout<<"========================\n";
                textColor(7);
                pauseScreen();
                break;
            case 19:
                cout<<"CASE 19 :: REGISTERED SELLERS\n";
                cout<<"==============================\n";
                if(isAdmin() == 1)
                {
                    showSellers();
                }
                else
                {
                    cout << "Admin/Employees only!\n";
                }
                textColor(14);
                cout<<"==============================\n";
                textColor(7);
                pauseScreen();
                break;
            case 20:
                cout<<"CASE 20 :: CONTACT & HELPLINE\n";
                cout<<"==============================\n";
                showHelpline();
                textColor(14);
                cout<<"==============================\n";
                textColor(7);
                pauseScreen();
                break;
            case 21:
                AIAssistant();
                break;
            case 22:
                cout<<"CASE 22 :: SAVE & EXIT\n";
                cout<<"=======================\n";
                saveProducts();
                saveCustomers();
                saveEmployees();
                cout << "Saved & Exited. Thank you!\n";
                textColor(14);
                cout<<"=======================\n";
                textColor(7);
                break;
            default:
                cout << "Invalid choice!\n";
                pauseScreen();
        }
    } while(choice != 22);
    return 0;
}
