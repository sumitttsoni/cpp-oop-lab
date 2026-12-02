#include<iostream>
#include<string>
using namespace std;

class Room
{
private:
    int room_no = 0;
    std::string guest = "";
    int nights = 1;

public:
    int get_room_no() const { return room_no; }
    std::string get_guest() const { return guest; }
    int get_nights() const { return nights; }

    void set_room_no(int n) { room_no = n; }
    void set_guest(std::string g) { guest = g; }

    void set_nights(int n)
    {
        if(n < 1)
            cout << "Invalid nights! Keeping old value." << endl;
        else
            nights = n;
    }

    void show()
    {
        cout << "Room " << get_room_no() << ", Guest: " << get_guest()
             << ", Nights: " << get_nights() << endl;
    }

    double bill(double rate)
    {
        return get_nights() * rate;
    }

    double bill(double rate, double discount_percent)
    {
        double total = get_nights() * rate;
        return total - total * discount_percent / 100;
    }

    double bill(double rate, double discount_percent, double gst_percent)
    {
        double total = bill(rate, discount_percent);
        return total + total * gst_percent / 100;
    }

    virtual double tariff() = 0;
};

class StandardRoom : public Room
{
protected:
    bool breakfast = false;

public:
    void set_breakfast(bool b) { breakfast = b; }
    bool get_breakfast() const { return breakfast; }

    double tariff()
    {
        if(breakfast)
            return 1500 + 200;
        return 1500;
    }
};

class DeluxeRoom : public Room
{
protected:
    double ac_charge = 0;

public:
    void set_ac_charge(double a) { ac_charge = a; }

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
protected:
    bool has_lounge = false;

public:
    void set_has_lounge(bool h) { has_lounge = h; }
    bool get_has_lounge() const { return has_lounge; }

    double tariff()
    {
        if(has_lounge)
            return 4000 + 500 + ac_charge;
        return 4000 + ac_charge;
    }
};

double basic_bill(const Room& r, double rate)
{
    return r.get_nights() * rate;
}

int main()
{
    StandardRoom s;
    s.set_room_no(101);
    s.set_guest("Ashok");
    s.set_nights(2);
    s.set_breakfast(true);

    cout << "Standard room" << endl;
    s.show();
    cout << "Breakfast: " << (s.get_breakfast() ? "Yes" : "No") << endl;

    DeluxeRoom d;
    d.set_room_no(102);
    d.set_guest("Rajesh");
    d.set_nights(3);
    d.set_ac_charge(500);

    cout << "\nDeluxe room" << endl;
    d.show();
    d.show_ac();

    SuiteRoom su;
    su.set_room_no(103);
    su.set_guest("Pinkesh");
    su.set_nights(1);
    su.set_ac_charge(1000);
    su.set_has_lounge(true);

    cout << "\nSuite room" << endl;
    su.show();
    su.show_ac();
    cout << "Lounge: " << (su.get_has_lounge() ? "Yes" : "No") << endl;

    cout << "\nTesting set_nights" << endl;
    s.set_nights(0);
    s.set_nights(-3);
    cout << "Nights still: " << s.get_nights() << endl;

    cout << "\nBills" << endl;
    cout << "Standard: " << basic_bill(s, 1500) << endl;
    cout << "Deluxe: " << basic_bill(d, 2500) << endl;
    cout << "Suite: " << basic_bill(su, 4000) << endl;

    cout << "\nOverloaded bill, 2 nights at 2000" << endl;
    cout << "Basic: " << s.bill(2000) << endl;
    cout << "With 10% discount: " << s.bill(2000, 10) << endl;
    cout << "With 10% discount and 12% GST: " << s.bill(2000, 10, 12) << endl;

    StandardRoom s2;
    s2.set_room_no(104);
    s2.set_guest("Raj");
    s2.set_nights(1);
    s2.set_breakfast(false);

    DeluxeRoom d2;
    d2.set_room_no(105);
    d2.set_guest("Patel");
    d2.set_nights(2);
    d2.set_ac_charge(700);

    SuiteRoom su2;
    su2.set_room_no(106);
    su2.set_guest("Neha");
    su2.set_nights(2);
    su2.set_ac_charge(1000);
    su2.set_has_lounge(false);

    cout << "\nTariff of one object from each class" << endl;
    cout << "StandardRoom: " << s.tariff() << endl;
    cout << "DeluxeRoom: " << d.tariff() << endl;
    cout << "SuiteRoom: " << su.tariff() << endl;

    Room* rooms[6] = {&s, &s2, &d, &d2, &su, &su2};
    double total_income = 0;

    cout << "\nDaily tariff through Room pointers" << endl;
    for(int i = 0; i < 6; i++)
    {
        cout << "Room " << rooms[i]->get_room_no() << " tariff: "
             << rooms[i]->tariff() << endl;
        total_income = total_income + rooms[i]->tariff();
    }
    cout << "Total daily income: " << total_income << endl;

    return 0;
}