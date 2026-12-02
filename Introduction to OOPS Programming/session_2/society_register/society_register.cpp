#include<iostream>
#include<string>
using namespace std;

class Flat
{
public:
    int flat_no;
    std::string owner;
    double due;

    void show()
    {
        cout << flat_no << " " << owner << " " << due << endl;
    }

    void pay_due(double amount);
    void add_fine(double amount);
};

void Flat::pay_due(double amount)
{
    if(amount > due)
        due = 0;
    else
        due = due - amount;
}

void Flat::add_fine(double amount)
{
    due = due + amount;
}

int main()
{
    Flat f;
    f.flat_no = 102;
    f.owner = "Rajesh";
    f.due = 1200;
    f.show();

    f.pay_due(500);
    f.show();
    f.pay_due(5000);
    f.show();
    f.add_fine(200);
    f.show();

    Flat flats[5];
    string names[5] = {"Ashok", "Rajesh", "Pinkesh", "Raj", "Patel"};
    double dues[5]  = {700, 2100, 1200, 1400, 900};
    double total = 0;

    for(int i = 0; i < 5; i++)
    {
        flats[i].flat_no = 101 + i;
        flats[i].owner = names[i];
        flats[i].due = dues[i];
    }

    for(int i = 0; i < 5; i++)
    {
        flats[i].show();
        total = total + flats[i].due;
    }
    cout << "Total outstanding due: " << total << endl;

    int number, choice;
    double amount;

    while(true)
    {
        cout << "\nEnter flat number (0 to stop): ";
        cin >> number;

        if(number == 0)
            break;

        if(number < 101 || number > 105)
        {
            cout << "Invalid flat number!" << endl;
            continue;
        }

        int i = number - 101;

        cout << "1. Pay due   2. Add fine : ";
        cin >> choice;
        cout << "Enter amount: ";
        cin >> amount;

        if(choice == 1)
            flats[i].pay_due(amount);
        else if(choice == 2)
            flats[i].add_fine(amount);
        else
            cout << "Invalid choice!" << endl;

        flats[i].show();
    }

    cout << "\nFinal register:" << endl;
    for(int i = 0; i < 5; i++)
        flats[i].show();

    return 0;
}