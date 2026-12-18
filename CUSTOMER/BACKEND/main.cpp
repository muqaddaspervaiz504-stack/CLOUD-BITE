
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Customer {
private:
    string name;
    string phone;
    string address;
    string password;

    // Cart Data
    string cartItem;
    int cartQuantity = 0;
    int cartTotal = 0;

public:

    // Customer Registration
    void registerCustomer() {
        cout << "\n===== CUSTOMER REGISTRATION =====" << endl;

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Phone: ";
        getline(cin, phone);

        cout << "Enter Address: ";
        getline(cin, address);

        cout << "Create Password: ";
        getline(cin, password);

        ofstream file("customers.txt", ios::app);

        if (file.is_open()) {
            file << name << endl;
            file << phone << endl;
            file << address << endl;
            file << password << endl;

            file.close();
            cout << "\nRegistration Successful!" << endl;
        }
        else {
            cout << "\nUnable to save customer data!" << endl;
        }
    }

    // Customer Login
    void loginCustomer() {
        string enteredPhone, enteredPassword;
        string savedName, savedPhone;
        string savedAddress, savedPassword;
        bool found = false;

        cout << "\n===== CUSTOMER LOGIN =====" << endl;

        cout << "Enter Phone: ";
        getline(cin, enteredPhone);

        cout << "Enter Password: ";
        getline(cin, enteredPassword);

        ifstream file("customers.txt");

        while (getline(file, savedName) &&
               getline(file, savedPhone) &&
               getline(file, savedAddress) &&
               getline(file, savedPassword)) {

            if (enteredPhone == savedPhone &&
                enteredPassword == savedPassword) {
                found = true;
                break;
            }
        }

        file.close();

        if (found) {
            cout << "\nLogin Successful! Welcome "
                 << savedName << endl;

            cout << "\n===== CUSTOMER DETAILS =====" << endl;
            cout << "Name: " << savedName << endl;
            cout << "Phone: " << savedPhone << endl;
            cout << "Address: " << savedAddress << endl;

            viewMenu();
        }
        else {
            cout << "\nInvalid Phone or Password!" << endl;
        }
    }

    // Food Menu
    void viewMenu() {
        int choice;

        cout << "\n===== CLOUD BITE MENU =====" << endl;
        cout << "1. Burgers" << endl;
        cout << "2. Pizza" << endl;
        cout << "3. Biryani" << endl;
        cout << "4. Rice Bowls" << endl;

        cout << "\nSelect Category: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            int burgerChoice, quantity;
            int price = 0;
            string burgerName;

            cout << "\n===== BURGERS =====" << endl;
            cout << "1. Zinger Burger - Rs. 450" << endl;
            cout << "2. Chicken Burger - Rs. 350" << endl;
            cout << "3. Beef Burger - Rs. 500" << endl;

            cout << "\nSelect Burger: ";
            cin >> burgerChoice;

            if (burgerChoice == 1) {
                burgerName = "Zinger Burger";
                price = 450;
            }
            else if (burgerChoice == 2) {
                burgerName = "Chicken Burger";
                price = 350;
            }
            else if (burgerChoice == 3) {
                burgerName = "Beef Burger";
                price = 500;
            }
            else {
                cout << "Invalid Burger Choice!" << endl;
                return;
            }

            cout << "Enter Quantity: ";
            cin >> quantity;
            cin.ignore();

            if (quantity <= 0) {
                cout << "Invalid Quantity!" << endl;
                return;
            }

            int total = price * quantity;

            // Save item in Cart
            cartItem = burgerName;
            cartQuantity = quantity;
            cartTotal = total;

            cout << "\n===== ORDER DETAILS =====" << endl;
            cout << "Burger: " << burgerName << endl;
            cout << "Price: Rs. " << price << endl;
            cout << "Quantity: " << quantity << endl;
            cout << "Total Bill: Rs. " << total << endl;
        }
        else if (choice == 2) {
            cout << "\nPizza - Coming Soon!" << endl;
        }
        else if (choice == 3) {
            cout << "\nBiryani - Coming Soon!" << endl;
        }
        else if (choice == 4) {
            cout << "\nRice Bowls - Coming Soon!" << endl;
        }
        else {
            cout << "\nInvalid Category!" << endl;
        }
    }

    // View Cart
    void viewCart() {
        cout << "\n===== YOUR CART =====" << endl;

        if (cartQuantity == 0) {
            cout << "Your cart is empty!" << endl;
        }
        else {
            cout << "Item: " << cartItem << endl;
            cout << "Quantity: " << cartQuantity << endl;
            cout << "Total Bill: Rs. " << cartTotal << endl;
        }
    }

    // Display Customer
    void displayCustomer() {
        cout << "\n===== CUSTOMER DETAILS =====" << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
    }
};

// Main Function
int main() {
    Customer c1;
    int choice;

    while (true) {
        cout << "\n===== CLOUD BITE =====" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "4. View Cart" << endl;

        cout << "Enter Choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            c1.registerCustomer();
        }
        else if (choice == 2) {
            c1.loginCustomer();
        }
        else if (choice == 3) {
            cout << "Thank you for visiting CLOUD BITE!" << endl;
            break;
        }
        else if (choice == 4) {
            c1.viewCart();
        }
        else {
            cout << "Invalid Choice!" << endl;
        }
    }

    return 0;
}
