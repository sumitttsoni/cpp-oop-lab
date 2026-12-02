#include<iostream>
#include<string>
using namespace std;

class Flat
{
public:
    int flat_no;
    std::string owner;
    double due;

    Flat()
    {
        flat_no = 0;
        owner = "Vacant";
        due = 0;
    }

    Flat(int no, std::string name, double amount)
    {
        flat_no = no;
        owner = name;
        due = amount;
    }

    Flat(const Flat& other)
    {
        flat_no = other.flat_no;
        owner = other.owner + " (copy)";
        due = other.due;
        cout << "Copy constructor called" << endl;
    }

    ~Flat()
    {
        cout << "Flat closed " << flat_no << endl;
    }

    void show()
    {
        cout << flat_no << " " << owner << " " << due << endl;
    }
};

void print_receipt(Flat f)
{
    cout << "Receipt: ";
    f.show();
}

int main()
{
    Flat a;
    Flat b(101, "Ashok", 1200);
    a.show();
    b.show();

    Flat flat_a(102, "Rajesh", 1500);
    Flat flat_b = flat_a;
    flat_b.due = 500;
    flat_a.show();
    flat_b.show();

    cout << "--- outer block start ---" << endl;
    {
        Flat p(201, "Neha", 800);
        p.show();
        cout << "--- inner block start ---" << endl;
        {
            Flat q(202, "Kiran", 900);
            q.show();
            Flat r(203, "Mehul", 1100);
            r.show();
        }
        cout << "--- inner block end ---" << endl;
    }
    cout << "--- outer block end ---" << endl;

    cout << "--- print_receipt call ---" << endl;
    print_receipt(flat_a);
    cout << "--- call finished ---" << endl;

    return 0;
}