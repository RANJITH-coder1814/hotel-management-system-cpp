#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class Customer {
public:
    int roomNo;
    string name, phone;
    int days;
    float bill;

    void input() {
        cout << "Enter Customer Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Phone Number: ";
        cin >> phone;
        cout << "Enter Room Number: ";
        cin >> roomNo;
        cout << "Enter Number of Days: ";
        cin >> days;
        bill = days * 1200; // Room charge per day
    }

    void display() const {
        cout << left << setw(10) << roomNo
             << setw(20) << name
             << setw(15) << phone
             << setw(10) << days
             << bill << endl;
    }
};

void bookRoom() {
    Customer c;
    ofstream fout("hotel.txt", ios::app);

    if (!fout) {
        cout << "File error!\n";
        return;
    }

    c.input();
    fout << c.roomNo << " " << c.name << " " << c.phone << " "
         << c.days << " " << c.bill << endl;

    fout.close();
    cout << "\nRoom Booked Successfully!\n";
}

void viewCustomers() {
    Customer c;
    ifstream fin("hotel.txt");

    if (!fin) {
        cout << "No records found!\n";
        return;
    }

    cout << "\nRoomNo   Name                 Phone          Days      Bill\n";
    cout << "---------------------------------------------------------------\n";

    while (fin >> c.roomNo >> c.name >> c.phone >> c.days >> c.bill) {
        c.display();
    }

    fin.close();
}

void checkout() {
    ifstream fin("hotel.txt");
    ofstream fout("temp.txt");

    int room;
    bool found = false;

    cout << "Enter Room Number for Checkout: ";
    cin >> room;

    Customer c;

    while (fin >> c.roomNo >> c.name >> c.phone >> c.days >> c.bill) {
        if (c.roomNo != room) {
            fout << c.roomNo << " " << c.name << " " << c.phone << " "
                 << c.days << " " << c.bill << endl;
        } else {
            cout << "\nTotal Bill: ₹" << c.bill << endl;
            found = true;
        }
    }

    fin.close();
    fout.close();

    remove("hotel.txt");
    rename("temp.txt", "hotel.txt");

    if (found)
        cout << "Checkout Successful!\n";
    else
        cout << "Room Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n====== Hotel Management System ======\n";
        cout << "1. Book Room\n";
        cout << "2. View Customers\n";
        cout << "3. Checkout\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: bookRoom(); break;
        case 2: viewCustomers(); break;
        case 3: checkout(); break;
        case 4: cout << "Exiting Program...\n"; break;
        default: cout << "Invalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}
