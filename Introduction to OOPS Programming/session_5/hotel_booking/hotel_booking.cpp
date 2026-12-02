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

    double bill(double rate)
    {
        return nights * rate;
    }

    double bill(double rate, double discount_percent)
    {
        double total = nights * rate;
        return total - total * discount_percent / 100;
    }

    double bill(double rate, double discount_percent, double gst_percent)
    {
        double total = bill(rate, discount_percent);
        return total + total * gst_percent / 100;
    }

    virtual double tariff()
    {
        return 1000;
    }
};

class StandardRoom : public Room
{
public:
    bool breakfast;

    double tariff()
    {
        if(breakfast)
            return 1500 + 200;
        return 1500;
    }
};

class DeluxeRoom : public Room
{
public:
    double ac_charge;

    void show_ac()
    {
        cout << "AC charge: " << ac_charge << endl;
    }

    double tariff()
    {
        return 2500 + ac_charge;
    }
};

class SuiteRoom : public DeluxeRoom
{
public:
    bool has_lounge;

    double tariff()
    {
        if(has_lounge)
            return 4000 + 500;
        return 4000;
    }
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

    Room r;
    r.room_no = 100;
    r.guest = "Test";
    r.nights = 2;

    cout << "\nOverloaded bill, 2 nights at 2000" << endl;
    cout << "Basic: " << r.bill(2000) << endl;
    cout << "With 10% discount: " << r.bill(2000, 10) << endl;
    cout << "With 10% discount and 12% GST: " << r.bill(2000, 10, 12) << endl;

    StandardRoom s2;
    s2.room_no = 104;
    s2.guest = "Raj";
    s2.nights = 1;
    s2.breakfast = false;

    DeluxeRoom d2;
    d2.room_no = 105;
    d2.guest = "Patel";
    d2.nights = 2;
    d2.ac_charge = 700;

    SuiteRoom su2;
    su2.room_no = 106;
    su2.guest = "Neha";
    su2.nights = 2;
    su2.ac_charge = 1000;
    su2.has_lounge = false;

    cout << "\nTariff of one object from each class" << endl;
    cout << "Room: " << r.tariff() << endl;
    cout << "StandardRoom: " << s.tariff() << endl;
    cout << "DeluxeRoom: " << d.tariff() << endl;
    cout << "SuiteRoom: " << su.tariff() << endl;

    Room* rooms[6] = {&s, &s2, &d, &d2, &su, &su2};
    double total_income = 0;

    cout << "\nDaily tariff through Room pointers" << endl;
    for(int i = 0; i < 6; i++)
    {
        cout << "Room " << rooms[i]->room_no << " tariff: "
             << rooms[i]->tariff() << endl;
        total_income = total_income + rooms[i]->tariff();
    }
    cout << "Total daily income: " << total_income << endl;

    return 0;
}