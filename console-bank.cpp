#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <algorithm>

using namespace std;

// centers "Islamic Bank Limited" and the given title under a matching separator
void printHeader(const string &title)
{
    string bankName = "Islamic Bank Limited";

    // width based on whichever string is longer, with a bit of padding on each side,
    int width = (int)max(bankName.size(), title.size()) + 4;
    string sep(width, '-');

    int bPad = (width - (int)bankName.size()) / 2;
    int tPad = (width - (int)title.size()) / 2;

    string prefix = "\t\t\t";
    cout << "\n"
         << prefix << string(bPad, ' ') << bankName << "\n";
    cout << prefix << sep << "\n";
    cout << prefix << string(tPad, ' ') << title << "\n";
    cout << prefix << sep << "\n\n";
}

// waits for Enter, then clears the screen
void pressEnterToContinue()
{
    cout << "\n  Press Enter to return to Dashboard...";
    cin.get();
    system("CLS");
}

// generates an account number in IBL-XXXX-XXXX format
string generateAccountNumber()
{
    string accNum = "IBL-";
    for (int i = 0; i < 4; i++)
        accNum += to_string(rand() % 10);
    accNum += "-";
    for (int i = 0; i < 4; i++)
        accNum += to_string(rand() % 10);
    return accNum;
}

// CNIC must be exactly 13 numeric digits
bool isValidCNIC(const string &s)
{
    if (s.length() != 13)
        return false;
    for (char c : s)
        if (!isdigit(c))
            return false;
    return true;
}

// phone number must be exactly 10 digits
bool isValidPhone(const string &s)
{
    if (s.length() != 10)
        return false;
    for (char c : s)
        if (!isdigit(c))
            return false;
    return true;
}

// PIN must be exactly 4 digits
bool isValidPIN(const string &s)
{
    if (s.length() != 4)
        return false;
    for (char c : s)
        if (!isdigit(c))
            return false;
    return true;
}

// ═════════════════════════════════════════════
//  Banking Class
// ═════════════════════════════════════════════
class banking
{
    bool accountCreated;

    struct customer
    {
        string accountNumber;
        string name;
        string cnic;
        string phone;
        int cash;
    } cust;

public:
    banking()
    {
        accountCreated = false;
        cust.cash = 0;
        cust.accountNumber = "";
    }

    // returns false when user chooses Logout
    bool options(const string &userPIN);

private:
    void printDashboard();
    void addAccount();
    void updateAccount(const string &userPIN);
    void displayDetails();
    void transactionArea(const string &userPIN);
};

// dashboard menu
void banking::printDashboard()
{
    system("CLS");
    printHeader("Dashboard");

    if (!accountCreated)
        cout << "  [1]  Add Account Details\n";
    else
        cout << "  [1]  Update Customer Information\n";

    cout << "  [2]  Display Customer Details\n";
    cout << "  [3]  Transaction Operations\n";
    cout << "  [4]  Logout\n";
    cout << "  [5]  Exit Application\n";
    cout << "\n  Select an option: ";
}

// first-time account setup
void banking::addAccount()
{
    system("CLS");
    printHeader("Add Account Details");

    string name;
    while (true)
    {
        cout << "  Account Holder Name (min. 5 characters) : ";
        getline(cin, name);
        if (name.length() >= 5)
            break;
        cout << "  [!] Name must be at least 5 characters. Please try again.\n\n";
    }

    string cnic;
    while (true)
    {
        cout << "  CNIC Number (13 digits, no dashes)      : ";
        cin >> cnic;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (isValidCNIC(cnic))
            break;
        cout << "  [!] CNIC must be exactly 13 numeric digits. Please try again.\n\n";
    }

    string phone;
    while (true)
    {
        cout << "  Phone Number (10 digits, exclude 0/+92)  : ";
        cin >> phone;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (isValidPhone(phone))
            break;
        cout << "  [!] Phone number must be exactly 10 digits. Please try again.\n\n";
    }

    cust.name = name;
    cust.cnic = cnic;
    cust.phone = phone;
    cust.accountNumber = generateAccountNumber();
    cust.cash = 0;
    accountCreated = true;

    cout << "\n  -----------------------------------------------\n";
    cout << "  Account details saved successfully.\n";
    cout << "  Your Account Number : " << cust.accountNumber << "\n";
    cout << "  -----------------------------------------------\n";

    pressEnterToContinue();
}

// update name, CNIC, phone — PIN required before any changes are saved
void banking::updateAccount(const string &userPIN)
{
    system("CLS");
    printHeader("Update Customer Information");

    cout << "  Current Account  : " << cust.accountNumber << "\n";
    cout << "  Current Name     : " << cust.name << "\n\n";

    string enteredPIN;
    while (true)
    {
        cout << "  Enter your 4-digit PIN to authorize update : ";
        cin >> enteredPIN;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (enteredPIN == userPIN)
            break;
        cout << "  [!] Incorrect PIN. Please try again.\n\n";
    }

    cout << "\n";

    string name;
    while (true)
    {
        cout << "  New Account Holder Name (min. 5 characters) : ";
        getline(cin, name);
        if (name.length() >= 5)
            break;
        cout << "  [!] Name must be at least 5 characters. Please try again.\n\n";
    }

    string cnic;
    while (true)
    {
        cout << "  New CNIC Number (13 digits, no dashes)      : ";
        cin >> cnic;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (isValidCNIC(cnic))
            break;
        cout << "  [!] CNIC must be exactly 13 numeric digits. Please try again.\n\n";
    }

    string phone;
    while (true)
    {
        cout << "  New Phone Number (10 digits, exclude 0/+92)  : ";
        cin >> phone;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (isValidPhone(phone))
            break;
        cout << "  [!] Phone number must be exactly 10 digits. Please try again.\n\n";
    }

    cust.name = name;
    cust.cnic = cnic;
    cust.phone = phone;

    cout << "\n  -----------------------------------------------\n";
    cout << "  Customer information updated successfully.\n";
    cout << "  -----------------------------------------------\n";

    pressEnterToContinue();
}

// display all stored account info
void banking::displayDetails()
{
    system("CLS");
    printHeader("Customer Account Details");

    if (!accountCreated)
    {
        cout << "  [!] Your information is Incomplete.\n";
        cout << "      Please select option [1] to Add Account Details first.\n";
    }
    else
    {
        cout << "  Account Number  : " << cust.accountNumber << "\n";
        cout << "  Account Holder  : " << cust.name << "\n";
        cout << "  CNIC            : " << cust.cnic << "\n";
        cout << "  Phone Number    : " << cust.phone << "\n";
        cout << "  Account Balance : PKR " << cust.cash << "\n";
    }

    pressEnterToContinue();
}

// deposit or withdraw — PIN verified before showing the menu
void banking::transactionArea(const string &userPIN)
{
    system("CLS");
    printHeader("Transaction Area");

    if (!accountCreated)
    {
        cout << "  [!] Access Denied.\n";
        cout << "      Please add your Account Details before performing transactions.\n";
        pressEnterToContinue();
        return;
    }

    // PIN verification
    string enteredPIN;
    while (true)
    {
        cout << "  Enter your 4-digit PIN for verification: ";
        cin >> enteredPIN;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (enteredPIN == userPIN)
            break;

        system("CLS");
        printHeader("Transaction Area");
        cout << "  [!] Incorrect PIN. Please try again.\n\n";
    }

    system("CLS");
    printHeader("Transaction Area");
    cout << "  Account Holder  : " << cust.name << "\n";
    cout << "  Current Balance : PKR " << cust.cash << "\n\n";
    cout << "  [1]  Deposit Amount\n";
    cout << "  [2]  Withdraw Amount\n";
    cout << "\n  Select an option: ";

    char select = getch();
    int amount;

    switch (select)
    {
    case '1':
        system("CLS");
        printHeader("Transaction Area");
        cout << "  Account Holder  : " << cust.name << "\n";
        cout << "  Current Balance : PKR " << cust.cash << "\n\n";
        cout << "  Enter Deposit Amount (PKR): ";
        cin >> amount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n  Processing your deposit. Please wait";
        for (int i = 0; i < 3; i++)
        {
            cout << ".";
            Sleep(600);
        }
        cust.cash += amount;
        cout << "\n\n  -----------------------------------------------\n";
        cout << "  Deposit Successful!\n";
        cout << "  Amount Deposited : PKR " << amount << "\n";
        cout << "  Updated Balance  : PKR " << cust.cash << "\n";
        cout << "  -----------------------------------------------\n";
        break;

    case '2':
        system("CLS");
        printHeader("Transaction Area");
        cout << "  Account Holder  : " << cust.name << "\n";
        cout << "  Current Balance : PKR " << cust.cash << "\n\n";

        while (true)
        {
            cout << "  Enter Withdrawal Amount (PKR): ";
            cin >> amount;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (amount <= cust.cash)
                break;
            cout << "  [!] Insufficient balance. Please enter a valid amount.\n\n";
        }

        cout << "\n  Processing your withdrawal. Please wait";
        for (int i = 0; i < 3; i++)
        {
            cout << ".";
            Sleep(600);
        }
        cust.cash -= amount;
        cout << "\n\n  -----------------------------------------------\n";
        cout << "  Withdrawal Successful!\n";
        cout << "  Amount Withdrawn : PKR " << amount << "\n";
        cout << "  Remaining Balance: PKR " << cust.cash << "\n";
        cout << "  -----------------------------------------------\n";
        break;

    default:
        cout << "\n  [!] Invalid option selected. Returning to dashboard.\n";
        break;
    }

    pressEnterToContinue();
}

// main options loop — returns false on logout so main() can re-show the login screen
bool banking::options(const string &userPIN)
{
    while (true)
    {
        printDashboard();
        char select = getch();

        switch (select)
        {
        case '1':
            if (!accountCreated)
                addAccount();
            else
                updateAccount(userPIN);
            break;

        case '2':
            displayDetails();
            break;

        case '3':
            transactionArea(userPIN);
            break;

        case '4':
            // Logout
            system("CLS");
            cout << "\n\n  You have been logged out successfully.\n";
            cout << "  Returning to the Login page...\n";
            Sleep(1500);
            system("CLS");
            return false;

        case '5':
            system("CLS");
            cout << "\n\n  Thank you for banking with Islamic Bank Limited.\n";
            cout << "  Have a great day!\n\n";
            Sleep(1500);
            ::exit(0);
            break;

        default:
            system("CLS");
            cout << "\n  [!] Invalid option. Please try again.\n";
            Sleep(1000);
            break;
        }
    }
}

// ═════════════════════════════════════════════
//  main()
// ═════════════════════════════════════════════
int main()
{
    srand((unsigned int)time(0));

    string uname, userPIN;

    // sign-up
    system("CLS");
    printHeader("Account Registration");

    while (true)
    {
        cout << "  Enter Your Name (min. 5 characters): ";
        getline(cin, uname);
        if (uname.length() >= 5)
            break;
        cout << "  [!] Name must be at least 5 characters. Please try again.\n\n";
    }

    while (true)
    {
        cout << "  Create a 4-digit PIN              : ";
        cin >> userPIN;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (isValidPIN(userPIN))
            break;
        cout << "  [!] PIN must be exactly 4 numeric digits. Please try again.\n\n";
    }

    cout << "\n  Creating your account. Please wait";
    for (int i = 0; i < 3; i++)
    {
        cout << ".";
        Sleep(700);
    }
    cout << "\n  Account registered successfully! Please proceed to login.\n";
    Sleep(1200);
    system("CLS");

    // login loop
    while (true)
    {
        printHeader("Login Here");

        string enteredName, enteredPIN;
        cout << "  Enter Your Name : ";
        getline(cin, enteredName);

        cout << "  Enter Your PIN  : ";
        cin >> enteredPIN;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (enteredName == uname && enteredPIN == userPIN)
        {
            system("CLS");
            banking obj;
            obj.options(userPIN);
        }
        else
        {
            system("CLS");
            printHeader("Login Here");
            cout << "  [!] Entered wrong Username or PIN!\n";
            cout << "      Please try again.\n";
            Sleep(1500);
            system("CLS");
        }
    }

    return 0;
}