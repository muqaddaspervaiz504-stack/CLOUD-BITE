#include <iostream>
#include <string>
using namespace std;

class Customer {
private:
    string name;
    string phone;
    string address;
public:
    Customer(string n, string p, string a) {
        name = n;
        phone = p;
        address = a;
    }
    void displayCustomer() {
        cout << "\n----- CUSTOMER DETAILS -----" << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
    }
};
int main() {
    Customer c1("Muqadas", "03001234567", "Karachi");
    c1.displayCustomer();
    return 0;
}