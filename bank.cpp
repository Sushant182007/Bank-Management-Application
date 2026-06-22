#include <iostream>
#include <fstream>
using namespace std;

class Bank {
public:
    int accNo;
    char name[30];
    float balance;

    void create() {
        cout << "Account No: ";
        cin >> accNo;
        cout << "Name: ";
        cin >> name;
        cout << "Balance: ";
        cin >> balance;
    }

    void display() {
        cout << "\nAcc No: " << accNo
             << "\nName: " << name
             << "\nBalance: " << balance << endl;
    }
};

int main() {
    Bank b;
    int ch;
    float amt;

    cout << "1.Create Account\n2.Deposit\n3.Withdraw\n4.Check Balance\n";
    cout << "Enter Choice: ";
    cin >> ch;

    if (ch == 1) {
        b.create();
        ofstream f("bank.dat", ios::binary);
        f.write((char*)&b, sizeof(b));
        f.close();
        cout << "Account Created!";
    }

    else {
        ifstream f("bank.dat", ios::binary);
        f.read((char*)&b, sizeof(b));
        f.close();

        if (ch == 2) {
            cout << "Amount: ";
            cin >> amt;
            b.balance += amt;
        }
        else if (ch == 3) {
            cout << "Amount: ";
            cin >> amt;
            if (amt <= b.balance)
                b.balance -= amt;
            else
                cout << "Insufficient Balance\n";
        }
        else if (ch == 4) {
            b.display();
        }

        ofstream out("bank.dat", ios::binary);
        out.write((char*)&b, sizeof(b));
        out.close();

        if (ch == 2 || ch == 3)
            cout << "Updated Balance: " << b.balance;
    }

    return 0;
}