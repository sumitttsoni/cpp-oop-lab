#include<iostream>
#include<fstream>
#include<string>
using namespace std;

const int MAX = 50;

class Item
{
private:
    string name;
    string category;
    double price;
    int quantity;

public:
    Item()
    {
        name = "";
        category = "";
        price = 0;
        quantity = 0;
    }

    string get_name() const { return name; }
    string get_category() const { return category; }
    double get_price() const { return price; }
    int get_quantity() const { return quantity; }

    void set_name(string n) { name = n; }
    void set_category(string c) { category = c; }
    void set_price(double p) { price = p; }
    void set_quantity(int q) { quantity = q; }
};

class Inventory
{
private:
    Item items[MAX];
    int count;

public:
    Inventory()
    {
        count = 0;
    }

    void add_item(string name, string category, double price, int quantity)
    {
        if(count >= MAX)
        {
            cout << "Inventory full" << endl;
            return;
        }
        items[count].set_name(name);
        items[count].set_category(category);
        items[count].set_price(price);
        items[count].set_quantity(quantity);
        count++;
    }

    void list_items()
    {
        if(count == 0)
        {
            cout << "No items" << endl;
            return;
        }
        for(int i = 0; i < count; i++)
        {
            cout << i + 1 << ". " << items[i].get_name() << " | "
                 << items[i].get_category() << " | Rs "
                 << items[i].get_price() << " | Qty "
                 << items[i].get_quantity() << endl;
        }
    }

    void edit_item(string name, double price, int quantity)
    {
        for(int i = 0; i < count; i++)
        {
            if(items[i].get_name() == name)
            {
                items[i].set_price(price);
                items[i].set_quantity(quantity);
                cout << "Item updated" << endl;
                return;
            }
        }
        cout << "Not found" << endl;
    }

    void delete_item(string name)
    {
        for(int i = 0; i < count; i++)
        {
            if(items[i].get_name() == name)
            {
                for(int j = i; j < count - 1; j++)
                    items[j] = items[j + 1];
                count--;
                cout << "Item deleted" << endl;
                return;
            }
        }
        cout << "Not found" << endl;
    }

    void save()
    {
        ofstream file("inventory.txt");
        if(!file.is_open())
        {
            cout << "Cannot save file" << endl;
            return;
        }
        for(int i = 0; i < count; i++)
        {
            file << items[i].get_name() << " "
                 << items[i].get_category() << " "
                 << items[i].get_price() << " "
                 << items[i].get_quantity() << endl;
        }
        file.close();
    }

    void load()
    {
        ifstream file("inventory.txt");
        if(!file)
            return;

        string name, category;
        double price;
        int quantity;

        while(count < MAX && file >> name >> category >> price >> quantity)
        {
            items[count].set_name(name);
            items[count].set_category(category);
            items[count].set_price(price);
            items[count].set_quantity(quantity);
            count++;
        }
    }

    void low_stock_report()
    {
        double total = 0;
        cout << "Low stock items (quantity below 10):" << endl;
        for(int i = 0; i < count; i++)
        {
            if(items[i].get_quantity() < 10)
                cout << items[i].get_name() << " - Qty "
                     << items[i].get_quantity() << endl;
            total = total + items[i].get_price() * items[i].get_quantity();
        }
        cout << "Total stock value: Rs " << total << endl;
    }
};

int main()
{
    Inventory inv;
    inv.load();

    int choice;
    string name, category;
    double price;
    int quantity;

    do
    {
        cout << "\n1 Add" << endl;
        cout << "2 List" << endl;
        cout << "3 Edit" << endl;
        cout << "4 Delete" << endl;
        cout << "5 Low stock report" << endl;
        cout << "6 Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice)
        {
        case 1:
            cout << "Name (one word): ";
            cin >> name;
            cout << "Category (one word): ";
            cin >> category;
            cout << "Price: ";
            cin >> price;
            cout << "Quantity: ";
            cin >> quantity;
            inv.add_item(name, category, price, quantity);
            break;
        case 2:
            inv.list_items();
            break;
        case 3:
            cout << "Name of item to edit: ";
            cin >> name;
            cout << "New price: ";
            cin >> price;
            cout << "New quantity: ";
            cin >> quantity;
            inv.edit_item(name, price, quantity);
            break;
        case 4:
            cout << "Name of item to delete: ";
            cin >> name;
            inv.delete_item(name);
            break;
        case 5:
            inv.low_stock_report();
            break;
        case 6:
            inv.save();
            cout << "Saved. Goodbye!" << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
        }
    } while(choice != 6);

    return 0;
}