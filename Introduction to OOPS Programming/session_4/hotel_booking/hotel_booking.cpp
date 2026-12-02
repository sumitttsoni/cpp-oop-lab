#include<iostream>
#include<string>
using namespace std;

class Room
{
public:
    int room_no;
    std::string guest;
    int nights;

    void show()
    {
        cout << "Room " << room_no << ", Guest: " << guest
             << ", Nights: " << nights << endl;
    }
};

class StandardRoom : public Room
{
public:
    bool breakfast;
};

class DeluxeRoom : public Room
{
public:
    double ac_charge;

    void show_ac()
    {
        cout << "AC charge: " << ac_charge << endl;
    }
};

class SuiteRoom : public DeluxeRoom
{
public:
    bool has_lounge;
};

double basic_bill(const Room& r, double rate)
{
    return r.nights * rate;
}

int main()
{
    StandardRoom s;
    s.room_no = 101;
    s.guest = "Ashok";
    s.nights = 2;
    s.breakfast = true;

    cout << "Standard room" << endl;
    s.show();
    cout << "Breakfast: " << (s.breakfast ? "Yes" : "No") << endl;

    DeluxeRoom d;
    d.room_no = 102;
    d.guest = "Rajesh";
    d.nights = 3;
    d.ac_charge = 500;

    cout << "\nDeluxe room" << endl;
    d.show();
    d.show_ac();

    SuiteRoom su;
    su.room_no = 103;
    su.guest = "Pinkesh";
    su.nights = 1;
    su.ac_charge = 1000;
    su.has_lounge = true;

    cout << "\nSuite room" << endl;
    su.show();
    su.show_ac();
    cout << "Lounge: " << (su.has_lounge ? "Yes" : "No") << endl;

    cout << "\nBills" << endl;
    cout << "Standard: " << basic_bill(s, 1500) << endl;
    cout << "Deluxe: " << basic_bill(d, 2500) << endl;
    cout << "Suite: " << basic_bill(su, 4000) << endl;

    return 0;
}