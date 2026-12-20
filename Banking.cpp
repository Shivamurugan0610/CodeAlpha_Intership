#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
using namespace std;

string getDate()
{
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", ltm);
    return string(buffer);
}

class Transaction
{
public:
    string type, date, details;
    double amount, balance;

    Transaction(string t, double a, double b, string d)
    {
        type = t;
        amount = a;
        balance = b;
        details = d;
        date = getDate();
    }

    void display()
    {
        cout << left << setw(20) << type
             << setw(15) << amount
             << setw(15) << balance
             << date << endl;
        if (!details.empty())
            cout << "   Details: " << details << endl;
    }
};

class Account
{
public:
    int accountNumber;
    string accountType;
    double balance;
    vector<Transaction> transactions;

    Account(int number, string type, double amount)
    {
        accountNumber = number;
        accountType = type;
        balance = amount;
        transactions.push_back(
            Transaction("Opening", amount, balance,
                        "Account opened"));
    }

    void deposit(double amount)
    {
        balance += amount;
        transactions.push_back(
            Transaction("Deposit", amount, balance,
                        "Money deposited"));
    }

    bool withdraw(double amount)
    {
        if (amount <= 0 || amount > balance)
            return false;

        balance -= amount;
        transactions.push_back(
            Transaction("Withdrawal", amount, balance,
                        "Money withdrawn"));
        return true;
    }
};

class Customer
{
public:
    int customerID;
    string name, phone;
    vector<Account> accounts;

    Customer(int id, string n, string p)
    {
        customerID = id;
        name = n;
        phone = p;
    }
};

class Bank
{
private:
    vector<Customer> customers;
    int nextCustomerID = 1001;
    int nextAccountNumber = 10001;

    Account* findAccount(int number)
    {
        for (auto &customer : customers)
        {
            for (auto &account : customer.accounts)
            {
                if (account.accountNumber == number)
                    return &account;
            }
        }
        return nullptr;
    }

public:
    void createCustomer()
    {
        string name, phone, type;
        double amount;

        cout << "Enter Customer Name: ";
        getline(cin >> ws, name);

        cout << "Enter Phone Number: ";
        cin >> phone;

        cout << "Enter Account Type (Savings/Current): ";
        cin >> type;

        cout << "Enter Initial Deposit: ";
        cin >> amount;

        if (amount < 0 ||
            (type != "Savings" && type != "Current"))
        {
            cout << "Invalid account details!\n";
            return;
        }

        Customer c(nextCustomerID++, name, phone);
        c.accounts.push_back(
            Account(nextAccountNumber++, type, amount));

        cout << "\nCustomer Created Successfully!\n";
        cout << "Customer ID: " << c.customerID << endl;
        cout << "Account Number: "
             << c.accounts[0].accountNumber << endl;

        customers.push_back(c);
    }

    void addAccount()
    {
        int id;
        string type;
        double amount;

        cout << "Enter Customer ID: ";
        cin >> id;

        for (auto &c : customers)
        {
            if (c.customerID == id)
            {
                cout << "Enter Account Type: ";
                cin >> type;

                cout << "Enter Initial Deposit: ";
                cin >> amount;

                if (amount < 0 ||
                    (type != "Savings" && type != "Current"))
                {
                    cout << "Invalid details!\n";
                    return;
                }

                c.accounts.push_back(
                    Account(nextAccountNumber++, type, amount));

                cout << "Additional Account Created!\n";
                cout << "Account Number: "
                     << c.accounts.back().accountNumber << endl;
                return;
            }
        }
        cout << "Customer Not Found!\n";
    }

    void depositMoney()
    {
        int number;
        double amount;

        cout << "Enter Account Number: ";
        cin >> number;

        Account *a = findAccount(number);

        if (!a)
        {
            cout << "Account Not Found!\n";
            return;
        }

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "Invalid Amount!\n";
            return;
        }

        a->deposit(amount);
        cout << "Deposit Successful!\n";
        cout << "Available Balance: " << a->balance << endl;
    }

    void withdrawMoney()
    {
        int number;
        double amount;

        cout << "Enter Account Number: ";
        cin >> number;

        Account *a = findAccount(number);

        if (!a)
        {
            cout << "Account Not Found!\n";
            return;
        }

        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        if (a->withdraw(amount))
            cout << "Withdrawal Successful!\n";
        else
            cout << "Invalid Amount or Insufficient Balance!\n";

        cout << "Available Balance: " << a->balance << endl;
    }

    void transferMoney()
    {
        int from, to;
        double amount;

        cout << "Enter Sender Account Number: ";
        cin >> from;

        cout << "Enter Receiver Account Number: ";
        cin >> to;

        if (from == to)
        {
            cout << "Cannot transfer to the same account!\n";
            return;
        }

        Account *sender = findAccount(from);
        Account *receiver = findAccount(to);

        if (!sender || !receiver)
        {
            cout << "Invalid Account Number!\n";
            return;
        }

        cout << "Enter Transfer Amount: ";
        cin >> amount;

        if (amount <= 0 || amount > sender->balance)
        {
            cout << "Transfer Failed! Check Amount or Balance.\n";
            return;
        }

        sender->balance -= amount;
        receiver->balance += amount;

        sender->transactions.push_back(
            Transaction("Transfer Out", amount,
                        sender->balance, "To Account " + to_string(to)));

        receiver->transactions.push_back(
            Transaction("Transfer In", amount,
                        receiver->balance, "From Account " + to_string(from)));

        cout << "Fund Transfer Successful!\n";
    }

    void transactionHistory()
    {
        int number;
        cout << "Enter Account Number: ";
        cin >> number;

        Account *a = findAccount(number);

        if (!a)
        {
            cout << "Account Not Found!\n";
            return;
        }

        cout << "\n========== TRANSACTION HISTORY ==========\n";
        cout << left << setw(20) << "Type"
             << setw(15) << "Amount"
             << setw(15) << "Balance"
             << "Date & Time\n";

        for (auto &t : a->transactions)
            t.display();
    }

    void displayCustomers()
    {
        if (customers.empty())
        {
            cout << "No Customer Records Found!\n";
            return;
        }

        cout << "\n========== CUSTOMER DETAILS ==========\n";

        for (auto &c : customers)
        {
            cout << "\nCustomer ID: " << c.customerID
                 << "\nName: " << c.name
                 << "\nPhone: " << c.phone << endl;

            for (auto &a : c.accounts)
            {
                cout << "Account Number: " << a.accountNumber
                     << "\nAccount Type: " << a.accountType
                     << "\nBalance: " << fixed << setprecision(2)
                     << a.balance << "\n";
            }
        }
    }
};

int main()
{
    Bank bank;
    int choice;

    do
    {
        cout << "\n========== BANKING MANAGEMENT SYSTEM ==========\n";
        cout << "1. Create Customer and Account\n";
        cout << "2. Open Additional Account\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Fund Transfer\n";
        cout << "6. View Transaction History\n";
        cout << "7. Display All Customers and Accounts\n";
        cout << "8. Exit\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: bank.createCustomer(); break;
        case 2: bank.addAccount(); break;
        case 3: bank.depositMoney(); break;
        case 4: bank.withdrawMoney(); break;
        case 5: bank.transferMoney(); break;
        case 6: bank.transactionHistory(); break;
        case 7: bank.displayCustomers(); break;
        case 8: cout << "Thank You for Using Our Bank!\n"; break;
        default: cout << "Invalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}