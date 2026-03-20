#include <iostream>
#include <fstream>
#include <sstream>
#include <windows.h>
using namespace std;

class Bill {
private:
    string Item;
    int Rate, Quantity;

public:
    Bill() : Item(""), Rate(0), Quantity(0) {}

    void setItem(string item) { Item = item; }
    void setRate(int rate) { Rate = rate; }
    void setQuant(int quant) { Quantity = quant; }

    string getItem() { return Item; }
    int getRate() { return Rate; }
    int getQuant() { return Quantity; }
};

void addItem(Bill b) {
    bool close = false;

    while (!close) {
        int choice;
        cout << "\t1.Add\n\t2.Close\n\tEnter Choice: ";
        cin >> choice;

        if (choice == 1) {
            system("cls");

            string item;
            int rate, quant;

            cout << "\tEnter Item Name: ";
            cin.ignore();
            getline(cin, item);

            cout << "\tEnter Rate: ";
            cin >> rate;

            cout << "\tEnter Quantity: ";
            cin >> quant;

            b.setItem(item);
            b.setRate(rate);
            b.setQuant(quant);

            ofstream out("Bill.txt", ios::app);

            if (!out) {
                cout << "Error opening file!\n";
            } else {
                out << b.getItem() << ":" << b.getRate() << ":" << b.getQuant() << endl;
                cout << "\tItem Added Successfully\n";
            }

            out.close();
            Sleep(2000);
        }

        else if (choice == 2) {
            close = true;
        }
    }
}

void printBill() {
    system("cls");
    int total = 0;
    bool close = false;

    while (!close) {
        int choice;
        cout << "\t1.Add Bill\n\t2.Close\n\tEnter Choice: ";
        cin >> choice;

        if (choice == 1) {
            string item;
            int quant;

            cout << "\tEnter Item: ";
            cin.ignore();
            getline(cin, item);

            cout << "\tEnter Quantity: ";
            cin >> quant;

            ifstream in("Bill.txt");
            ofstream out("BillTemp.txt");

            string line;
            bool found = false;

            while (getline(in, line)) {
                stringstream ss(line);
                string itemName;
                int rate, qty;

                getline(ss, itemName, ':');
                ss >> rate;
                ss.ignore();
                ss >> qty;

                if (item == itemName) {
                    found = true;

                    if (quant <= qty) {
                        int amount = rate * quant;

                        cout << "Item | Rate | Qty | Amount\n";
                        cout << itemName << " " << rate << " " << quant << " " << amount << endl;

                        qty -= quant;
                        total += amount;

                        out << itemName << ":" << rate << ":" << qty << endl;
                    } else {
                        cout << "Not enough stock!\n";
                        out << line << endl;
                    }
                } else {
                    out << line << endl;
                }
            }

            if (!found) {
                cout << "Item not found!\n";
            }

            in.close();
            out.close();

            remove("Bill.txt");
            rename("BillTemp.txt", "Bill.txt");

            Sleep(2000);
        }

        else if (choice == 2) {
            close = true;
        }
    }

    system("cls");
    cout << "\nTotal Bill: " << total << endl;
    cout << "Thanks for shopping!\n";
    Sleep(3000);
}

int main() {
    Bill b;
    bool isExit = false;

    while (!isExit) {
        system("cls");

        int val;
        cout << "Super Market Billing System\n";
        cout << "1. Add Item\n2. Print Bill\n3. Exit\nEnter Choice: ";
        cin >> val;

        if (val == 1) {
            addItem(b);
        }
        else if (val == 2) {
            printBill();
        }
        else if (val == 3) {
            isExit = true;
            cout << "Good Luck!\n";
        }
    }

    return 0;
}