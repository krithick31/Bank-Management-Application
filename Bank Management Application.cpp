#include<iostream>
#include<fstream>
#include<cstring>

using namespace std;

class BankUser
{
private:
    int accountNo;
    char customerName[50];
    float balance;

public:

    void createAccount()
    {
        cout<<"\nEnter Account Number : ";
        cin>>accountNo;

        cin.ignore();

        cout<<"Enter Customer Name : ";
        cin.getline(customerName,50);

        cout<<"Enter Initial Deposit : ";
        cin>>balance;
    }

    void displayInfo()
    {
        cout<<"\n------------------------";
        cout<<"\nAccount Number : "<<accountNo;
        cout<<"\nCustomer Name  : "<<customerName;
        cout<<"\nBalance Amount : "<<balance;
        cout<<"\n------------------------\n";
    }

    int getAccount()
    {
        return accountNo;
    }

    void depositMoney(float amount)
    {
        balance += amount;
        cout<<"\nDeposit Successful!";
    }

    void withdrawMoney(float amount)
    {
        if(amount>balance)
        {
            cout<<"\nInsufficient Balance!";
        }
        else
        {
            balance-=amount;
            cout<<"\nWithdrawal Successful!";
        }
    }

    float getBalance()
    {
        return balance;
    }
};


//Create account
void addCustomer()
{
    BankUser obj;

    ofstream file("bankData.dat",
                  ios::binary|ios::app);

    obj.createAccount();

    file.write((char*)&obj,
               sizeof(obj));

    file.close();

    cout<<"\nAccount Created Successfully\n";
}


//Display all
void showCustomers()
{
    BankUser obj;

    ifstream file("bankData.dat",
                  ios::binary);

    while(file.read((char*)&obj,
                     sizeof(obj)))
    {
        obj.displayInfo();
    }

    file.close();
}


//Deposit
void depositAmount()
{
    int acc;
    float amount;
    bool found=false;

    BankUser obj;

    fstream file("bankData.dat",
                 ios::binary|
                 ios::in|
                 ios::out);

    cout<<"\nEnter Account Number : ";
    cin>>acc;

    while(file.read((char*)&obj,
                     sizeof(obj)))
    {
        if(obj.getAccount()==acc)
        {
            cout<<"Enter Deposit Amount : ";
            cin>>amount;

            obj.depositMoney(amount);

            file.seekp(-sizeof(obj),
                       ios::cur);

            file.write((char*)&obj,
                       sizeof(obj));

            found=true;
            break;
        }
    }

    if(found==false)
    {
        cout<<"\nAccount Not Found";
    }

    file.close();
}


//Withdraw
void withdrawAmount()
{
    int acc;
    float amount;
    bool found=false;

    BankUser obj;

    fstream file("bankData.dat",
                 ios::binary|
                 ios::in|
                 ios::out);

    cout<<"\nEnter Account Number : ";
    cin>>acc;

    while(file.read((char*)&obj,
                     sizeof(obj)))
    {
        if(obj.getAccount()==acc)
        {
            cout<<"Enter Withdraw Amount : ";
            cin>>amount;

            obj.withdrawMoney(amount);

            file.seekp(-sizeof(obj),
                       ios::cur);

            file.write((char*)&obj,
                       sizeof(obj));

            found=true;
            break;
        }
    }

    if(found==false)
    {
        cout<<"\nAccount Not Found";
    }

    file.close();
}


//Balance inquiry
void checkBalance()
{
    int acc;
    bool found=false;

    BankUser obj;

    ifstream file("bankData.dat",
                  ios::binary);

    cout<<"\nEnter Account Number : ";
    cin>>acc;

    while(file.read((char*)&obj,
                     sizeof(obj)))
    {
        if(obj.getAccount()==acc)
        {
            cout<<"\nCurrent Balance : "
                <<obj.getBalance();

            found=true;
            break;
        }
    }

    if(found==false)
        cout<<"\nAccount Not Found";

    file.close();
}


int main()
{
    int choice;

    do
    {
        cout<<"\n====== BANK MANAGEMENT ======";

        cout<<"\n1.Create Account";
        cout<<"\n2.View Customers";
        cout<<"\n3.Deposit Money";
        cout<<"\n4.Withdraw Money";
        cout<<"\n5.Check Balance";
        cout<<"\n6.Exit";

        cout<<"\nEnter Choice : ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                addCustomer();
                break;

            case 2:
                showCustomers();
                break;

            case 3:
                depositAmount();
                break;

            case 4:
                withdrawAmount();
                break;

            case 5:
                checkBalance();
                break;

            case 6:
                cout<<"\nThank You...\n";
                break;

            default:
                cout<<"\nInvalid Choice";
        }

    }while(choice!=6);

    return 0;
}