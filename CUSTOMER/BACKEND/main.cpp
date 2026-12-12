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
public:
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
   void loginCustomer() {
    string enteredPhone, enteredPassword;
    string savedName, savedPhone, savedAddress, savedPassword;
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
    void viewMenu() {
    cout << "\n===== CLOUD BITE MENU =====" << endl;
    cout << "1. Burgers" << endl;
    cout << "2. Pizza" << endl;
    cout << "3. Biryani" << endl;
    cout << "4. Rice Bowls" << endl;
}
    void displayCustomer() {
        cout << "\n===== CUSTOMER DETAILS =====" << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
    }
};

int main() {
    Customer c1;
    int choice;

    while (true) {
        cout << "\n===== CLOUD BITE =====" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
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
        else {
            cout << "Invalid Choice!" << endl;
        }
    }
    return 0;
}