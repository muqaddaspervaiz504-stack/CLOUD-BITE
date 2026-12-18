
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

class Customer {
private:
    string name, phone, address, password;
    int orderID = 1001;

    vector<string> cartItems;
    vector<int> cartQuantities;
    vector<int> cartPrices;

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

                name = savedName;
                phone = savedPhone;
                address = savedAddress;
                password = savedPassword;

                found = true;
                break;
            }
        }

        file.close();

        if (found) {
            cout << "\nLogin Successful! Welcome "
                 << name << endl;

            displayCustomer();
            viewMenu();
        }
        else {
            cout << "\nInvalid Phone or Password!" << endl;
        }
    }

    // Food Menu
    void viewMenu() {
        int choice;

        while (true) {
            cout << "\n===== CLOUD BITE MENU =====" << endl;
            cout << "1. Burgers" << endl;
            cout << "2. Pizza" << endl;
            cout << "3. Biryani" << endl;
            cout << "4. Rice Bowls" << endl;
            cout << "5. Back to Main Menu" << endl;

            cout << "\nSelect Category: ";
            cin >> choice;

            if (choice == 5) {
                cout << "\nReturning to Main Menu..." << endl;
                break;
            }

            int itemChoice, quantity;
            int price = 0;
            string itemName;

            if (choice == 1) {
                cout << "\n===== BURGERS =====" << endl;
                cout << "1. Zinger Burger - Rs. 450" << endl;
                cout << "2. Chicken Burger - Rs. 350" << endl;
                cout << "3. Beef Burger - Rs. 500" << endl;

                cout << "Select Burger: ";
                cin >> itemChoice;

                if (itemChoice == 1) {
                    itemName = "Zinger Burger";
                    price = 450;
                }
                else if (itemChoice == 2) {
                    itemName = "Chicken Burger";
                    price = 350;
                }
                else if (itemChoice == 3) {
                    itemName = "Beef Burger";
                    price = 500;
                }
            }

            else if (choice == 2) {
                cout << "\n===== PIZZA MENU =====" << endl;
                cout << "1. Chicken Tikka Pizza - Rs. 900" << endl;
                cout << "2. Fajita Pizza - Rs. 1000" << endl;
                cout << "3. Malai Boti Pizza - Rs. 1100" << endl;

                cout << "Select Pizza: ";
                cin >> itemChoice;

                if (itemChoice == 1) {
                    itemName = "Chicken Tikka Pizza";
                    price = 900;
                }
                else if (itemChoice == 2) {
                    itemName = "Fajita Pizza";
                    price = 1000;
                }
                else if (itemChoice == 3) {
                    itemName = "Malai Boti Pizza";
                    price = 1100;
                }
            }

            else if (choice == 3) {
                cout << "\n===== BIRYANI MENU =====" << endl;
                cout << "1. Chicken Biryani - Rs. 350" << endl;
                cout << "2. Beef Biryani - Rs. 450" << endl;
                cout << "3. Special Biryani - Rs. 500" << endl;

                cout << "Select Biryani: ";
                cin >> itemChoice;

                if (itemChoice == 1) {
                    itemName = "Chicken Biryani";
                    price = 350;
                }
                else if (itemChoice == 2) {
                    itemName = "Beef Biryani";
                    price = 450;
                }
                else if (itemChoice == 3) {
                    itemName = "Special Biryani";
                    price = 500;
                }
            }

            else if (choice == 4) {
                cout << "\n===== RICE BOWLS =====" << endl;
                cout << "1. Chicken Rice Bowl - Rs. 400" << endl;
                cout << "2. Beef Rice Bowl - Rs. 500" << endl;
                cout << "3. Special Rice Bowl - Rs. 600" << endl;

                cout << "Select Rice Bowl: ";
                cin >> itemChoice;

                if (itemChoice == 1) {
                    itemName = "Chicken Rice Bowl";
                    price = 400;
                }
                else if (itemChoice == 2) {
                    itemName = "Beef Rice Bowl";
                    price = 500;
                }
                else if (itemChoice == 3) {
                    itemName = "Special Rice Bowl";
                    price = 600;
                }
            }

            else {
                cout << "Invalid Category!" << endl;
                continue;
            }

            if (price == 0) {
                cout << "Invalid Item Choice!" << endl;
                continue;
            }

            cout << "Enter Quantity: ";
            cin >> quantity;

            if (quantity <= 0) {
                cout << "Invalid Quantity!" << endl;
                continue;
            }

            int total = price * quantity;

            cartItems.push_back(itemName);
            cartQuantities.push_back(quantity);
            cartPrices.push_back(price);

            cout << "\n===== ORDER DETAILS =====" << endl;
            cout << "Item: " << itemName << endl;
            cout << "Price: Rs. " << price << endl;
            cout << "Quantity: " << quantity << endl;
            cout << "Total Bill: Rs. " << total << endl;
            cout << "Item added to cart successfully!" << endl;
        }
    }

    // View Cart
    void viewCart() {
        cout << "\n===== YOUR CART =====" << endl;

        if (cartItems.empty()) {
            cout << "Your cart is empty!" << endl;
            return;
        }

        int grandTotal = 0;

        for (int i = 0; i < cartItems.size(); i++) {
            int itemTotal = cartPrices[i] * cartQuantities[i];

            cout << "\nItem: " << cartItems[i] << endl;
            cout << "Price: Rs. " << cartPrices[i] << endl;
            cout << "Quantity: " << cartQuantities[i] << endl;
            cout << "Total: Rs. " << itemTotal << endl;

            grandTotal += itemTotal;
        }

        cout << "\nGrand Total: Rs. " << grandTotal << endl;
    }

    // Remove Item
    void removeItem() {
        if (cartItems.empty()) {
            cout << "\nYour cart is empty!" << endl;
            return;
        }

        cout << "\n===== REMOVE ITEM =====" << endl;

        for (int i = 0; i < cartItems.size(); i++) {
            cout << i + 1 << ". " << cartItems[i] << endl;
        }

        int choice;
        cout << "Enter item number: ";
        cin >> choice;

        if (choice < 1 || choice > cartItems.size()) {
            cout << "Invalid item number!" << endl;
            return;
        }

        cartItems.erase(cartItems.begin() + choice - 1);
        cartQuantities.erase(cartQuantities.begin() + choice - 1);
        cartPrices.erase(cartPrices.begin() + choice - 1);

        cout << "Item removed successfully!" << endl;
    }

    // Clear Cart
    void clearCart() {
        cartItems.clear();
        cartQuantities.clear();
        cartPrices.clear();

        cout << "\nYour cart has been cleared!" << endl;
    }

    // Save Order
    bool saveOrder(int total) {
        ofstream file("orders.txt", ios::app);

        if (!file.is_open()) {
            cout << "\nUnable to save order!" << endl;
            return false;
        }

        file << "Order ID: " << orderID << endl;
        file << "Customer Name: " << name << endl;
        file << "Customer Phone: " << phone << endl;

        for (int i = 0; i < cartItems.size(); i++) {
            file << cartItems[i] << " x "
                 << cartQuantities[i] << endl;
        }

        file << "Total Bill: Rs. " << total << endl;
        file << "Payment Method: Cash on Delivery" << endl;
        file << "Payment Status: Pending" << endl;
        file << "Order Status: Pending" << endl;
        file << "--------------------------" << endl;

        file.close();

        cout << "\nOrder saved successfully!" << endl;
        cout << "Your Order ID: " << orderID << endl;

        orderID++;

        return true;
    }

    // Checkout
    void checkout() {
        if (cartItems.empty()) {
            cout << "\nYour cart is empty!" << endl;
            return;
        }

        int grandTotal = 0;

        cout << "\n===== CHECKOUT =====" << endl;

        for (int i = 0; i < cartItems.size(); i++) {
            int itemTotal = cartPrices[i] * cartQuantities[i];

            cout << cartItems[i] << " x "
                 << cartQuantities[i]
                 << " = Rs. " << itemTotal << endl;

            grandTotal += itemTotal;
        }

        cout << "\nGrand Total: Rs. " << grandTotal << endl;

        cout << "\n===== PAYMENT METHOD =====" << endl;
        cout << "1. Cash on Delivery" << endl;

        int paymentChoice;
        cout << "Select Payment Method: ";
        cin >> paymentChoice;

        if (paymentChoice != 1) {
            cout << "Invalid Payment Method!" << endl;
            return;
        }

        char confirm;
        cout << "Confirm Order? (Y/N): ";
        cin >> confirm;

        if (confirm == 'Y' || confirm == 'y') {
            if (saveOrder(grandTotal)) {
                cout << "\nOrder placed successfully!" << endl;
                cout << "Payment Method: Cash on Delivery" << endl;
                cout << "Payment Status: Pending" << endl;
                cout << "Thank you for ordering from CLOUD BITE!" << endl;

                cartItems.clear();
                cartQuantities.clear();
                cartPrices.clear();
            }
        }
        else {
            cout << "\nOrder cancelled. Your cart is saved." << endl;
        }
    }

    // View Order History
    void viewOrderHistory() {
        ifstream file("orders.txt");

        if (!file.is_open()) {
            cout << "\nNo order history found!" << endl;
            return;
        }

        string line;
        bool found = false;

        cout << "\n===== ORDER HISTORY =====" << endl;

        while (getline(file, line)) {
            cout << line << endl;
            found = true;
        }

        file.close();

        if (!found) {
            cout << "No previous orders!" << endl;
        }
    }

    // Display Customer
    void displayCustomer() {
        cout << "\n===== CUSTOMER DETAILS =====" << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
    }

    // Update Profile
    void updateProfile() {
        if (phone.empty()) {
            cout << "\nPlease login first!" << endl;
            return;
        }

        string oldPhone = phone;

        cout << "\n===== UPDATE PROFILE =====" << endl;

        cout << "Enter New Name: ";
        getline(cin >> ws, name);

        cout << "Enter New Phone: ";
        getline(cin, phone);

        cout << "Enter New Address: ";
        getline(cin, address);

        cout << "Enter New Password: ";
        getline(cin, password);

        ifstream input("customers.txt");
        ofstream output("temp.txt");

        if (!input.is_open() || !output.is_open()) {
            cout << "\nUnable to update profile file!" << endl;
            return;
        }

        string savedName, savedPhone;
        string savedAddress, savedPassword;

        while (getline(input, savedName) &&
               getline(input, savedPhone) &&
               getline(input, savedAddress) &&
               getline(input, savedPassword)) {

            if (savedPhone == oldPhone) {
                output << name << endl;
                output << phone << endl;
                output << address << endl;
                output << password << endl;
            }
            else {
                output << savedName << endl;
                output << savedPhone << endl;
                output << savedAddress << endl;
                output << savedPassword << endl;
            }
        }

        input.close();
        output.close();

        remove("customers.txt");
        rename("temp.txt", "customers.txt");

        cout << "\nProfile updated successfully!" << endl;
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
        cout << "5. Remove Item from Cart" << endl;
        cout << "6. Clear Cart" << endl;
        cout << "7. Checkout" << endl;
        cout << "8. View Order History" << endl;
        cout << "9. Update Customer Profile" << endl;

        cout << "\nEnter Choice: ";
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
        else if (choice == 5) {
            c1.removeItem();
        }
        else if (choice == 6) {
            c1.clearCart();
        }
        else if (choice == 7) {
            c1.checkout();
        }
        else if (choice == 8) {
            c1.viewOrderHistory();
        }
        else if (choice == 9) {
            c1.updateProfile();
        }
        else {
            cout << "Invalid Choice!" << endl;
        }
    }

    return 0;
}
