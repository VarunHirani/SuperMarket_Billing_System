#include <iostream>
#include <fstream>
#include <sstream>
#include <windows.h>

using namespace std;

class Bill {
private:
    string item;
    int rate;
    int quantity;

public:
    Bill() : item(""), rate(0), quantity(0) {}

    void setItem(const string& i) { item = i; }
    void setRate(int r) { rate = r; }
    void setQuantity(int q) { quantity = q; }

    string getItem() const { return item; }
    int getRate() const { return rate; }
    int getQuantity() const { return quantity; }
};

void addItem() {
    bool close = false;

    while (!close) {
        system("cls");
        int choice;

        cout << "\t1. Add Item\n";
        cout << "\t2. Close\n";
        cout << "\tEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            system("cls");

            Bill b;
            string item;
            int rate, quantity;

            cout << "\tEnter Item Name: ";
            cin >> item;
            cout << "\tEnter Rate: ";
            cin >> rate;
            cout << "\tEnter Quantity: ";
            cin >> quantity;

            b.setItem(item);
            b.setRate(rate);
            b.setQuantity(quantity);

            ofstream out("Bill.txt", ios::app);
            if (!out) {
                cout << "\tError opening file!\n";
            } else {
                out << b.getItem() << "," << b.getRate() << "," << b.getQuantity() << endl;
                cout << "\tItem added successfully!\n";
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
        system("cls");
        int choice;

        cout << "\t1. Add to Bill\n";
        cout << "\t2. Close Session\n";
        cout << "\tEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            string reqItem;
            int reqQty;

            cout << "\tEnter Item Name: ";
            cin >> reqItem;
            cout << "\tEnter Quantity: ";
            cin >> reqQty;

            ifstream in("Bill.txt");
            ofstream temp("Temp.txt");

            bool found = false;
            string line;

            while (getline(in, line)) {
                string item;
                int rate, qty;

                stringstream ss(line);
                getline(ss, item, ',');
                ss >> rate;
                ss.ignore();
                ss >> qty;

                if (item == reqItem) {
                    found = true;
                    if (reqQty <= qty) {
                        int amount = rate * reqQty;
                        total += amount;
                        qty -= reqQty;

                        cout << "\n\tItem  Rate  Qty  Amount\n";
                        cout << "\t" << item << "   " << rate << "   " << reqQty << "   " << amount << "\n\n";
                    } else {
                        cout << "\tInsufficient stock!\n";
                    }
                }
                temp << item << "," << rate << "," << qty << endl;
            }

            if (!found) {
                cout << "\tItem not found!\n";
            }

            in.close();
            temp.close();

            remove("Bill.txt");
            rename("Temp.txt", "Bill.txt");

            Sleep(2500);
        }
        else if (choice == 2) {
            close = true;
        }
    }

    system("cls");
    cout << "\n\tTotal Bill: " << total << endl;
    cout << "\tThanks for shopping!\n";
    Sleep(4000);
}

int main() {
    bool exit = false;

    while (!exit) {
        system("cls");
        int choice;

        cout << "\tSuper Market Billing System\n";
        cout << "\t----------------------------\n";
        cout << "\t1. Add Item\n";
        cout << "\t2. Print Bill\n";
        cout << "\t3. Exit\n";
        cout << "\tEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addItem();
            break;
        case 2:
            printBill();
            break;
        case 3:
            exit = true;
            break;
        default:
            cout << "\tInvalid choice!\n";
            Sleep(1500);
        }
    }
    return 0;
}
