#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Bank
{
private:
    int accountNo;
    string name;
    float balance;

public:
    void createAccount()
    {
        ofstream file("bank.txt", ios::app);

        cout << "\nEnter Account Number: ";
        cin >> accountNo;
        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        file << accountNo << " "
             << name << " "
             << balance << endl;

        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    void deposit()
    {
        ifstream file("bank.txt");
        ofstream temp("temp.txt");

        int accNo, searchAcc;
        string cname;
        float bal, amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> searchAcc;

        while(file >> accNo >> cname >> bal)
        {
            if(accNo == searchAcc)
            {
                cout << "Enter Deposit Amount: ";
                cin >> amount;

                bal += amount;

                found = true;

                cout << "\nAmount Deposited Successfully!\n";
                cout << "Updated Balance: " << bal << endl;
            }

            temp << accNo << " "
                 << cname << " "
                 << bal << endl;
        }

        file.close();
        temp.close();

        remove("bank.txt");
        rename("temp.txt","bank.txt");

        if(!found)
            cout << "\nAccount Not Found!\n";
    }
    void withdraw()
    {
        ifstream file("bank.txt");
        ofstream temp("temp.txt");

        int accNo, searchAcc;
        string cname;
        float bal, amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> searchAcc;

        while(file >> accNo >> cname >> bal)
        {
            if(accNo == searchAcc)
            {
                cout << "Enter Withdrawal Amount: ";
                cin >> amount;

                if(amount <= bal)
                {
                    bal -= amount;
                    cout << "\nWithdrawal Successful!\n";
                    cout << "Remaining Balance: " << bal << endl;
                }
                else
                {
                    cout << "\nInsufficient Balance!\n";
                }

                found = true;
            }

            temp << accNo << " "
                 << cname << " "
                 << bal << endl;
        }

        file.close();
        temp.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");

        if(!found)
            cout << "\nAccount Not Found!\n";
    }

    void checkBalance()
    {
        ifstream file("bank.txt");

        int accNo, searchAcc;
        string cname;
        float bal;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> searchAcc;

        while(file >> accNo >> cname >> bal)
        {
            if(accNo == searchAcc)
            {
                cout << "\nAccount Number : " << accNo << endl;
                cout << "Customer Name  : " << cname << endl;
                cout << "Balance        : " << bal << endl;

                found = true;
                break;
            }
        }

        file.close();

        if(!found)
            cout << "\nAccount Not Found!\n";
    }

    void displayAccounts()
    {
        ifstream file("bank.txt");

        int accNo;
        string cname;
        float bal;

        cout << "\n========== ACCOUNT DETAILS ==========\n";

        while(file >> accNo >> cname >> bal)
        {
            cout << "Account No : " << accNo << endl;
            cout << "Name       : " << cname << endl;
            cout << "Balance    : " << bal << endl;
            cout << "-------------------------------------\n";
        }

        file.close();
    }
};

int main()
{
    Bank bank;
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "     BANK MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display Account Details\n";
        cout << "6. Exit\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                bank.createAccount();
                break;

            case 2:
                bank.deposit();
                break;

            case 3:
                bank.withdraw();
                break;

            case 4:
                bank.checkBalance();
                break;

            case 5:
                bank.displayAccounts();
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}