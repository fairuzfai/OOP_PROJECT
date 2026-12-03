// OOP Final Project - starter code
// Name : Fairuzia Safira
// NIM  : 25/554717/TK/62475
// Here I use my NIU
// Domain (from NIM): Laundry    K = 71      RATE = 7100     MAX = 10

#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

const int K = 71;
const int RATE = K*100;
const int MAX = 5 + (K%6);

class Service {
    private:
        string name;
        string phone;

    public:
        Service(string n, string p) : name(n),phone(p) {}
        virtual ~Service() = default;

        const string getName() {
            return name;
        }

        const string getPhone() {
            return phone;
        }
        bool ValidUnits(int units) {
            return units >= 1 && units <= MAX;
        }

        virtual string type() const = 0;
        virtual int cost(int units) const = 0;
};

class WashOnly : public Service {
    public:
        WashOnly(string n, string p) : Service(n,p) {}
        string type() const override {
            return "Wash Only";
        }
        int cost(int units) const override {
            return units * RATE;
        }


};

class WashAndIron : public Service {
    public:
        WashAndIron(string n, string p) : Service(n,p) {}
        string type() const override {
            return "Wash And Iron";
        }
        int cost(int units) const override {
            return units * RATE*2; 
        }
};

class LaundryManager {
    private:
        vector<unique_ptr<Service>> items;

    public:
        bool addItem(int t,string n, string p) {
            try {
                if(t == 1) {
                    items.push_back(make_unique<WashOnly>(n,p));
                }
                else if (t == 2) {
                    items.push_back(make_unique<WashAndIron>(n,p));
                }
                else {
                    return false;
                }
                return true;
            } 
            catch(const invalid_argument& e) {
                cout << "Error" << e.what() << "/n";
                return false;
            }
        }
        void list() {
            if(items.empty()) {
                cout << "No items";
                    return;
            }
            for (size_t i = 0; i <items.size(); ++i){
                cout << (i+1) <<". " << items[i]->getName()<< " | " << items[i]->getPhone() << " | " << items[i]->type()<<"\n"; 
            }
        }
        void transaction(int ID, int units) {
            if (ID < 1 ||  ID > static_cast<int>(items.size())) {
                cout << "invalid \n";
                return;
            }

            Service& item = *items[ID - 1];
            if (!item.ValidUnits(units)) {
                cout << "invalid weight. max " << MAX << " kg \n";
                return;
            }
            cout << item.getName() << " | "<< item.type() << " | "<< units << " kg | Rp" << item.cost(units) << "\n";
    }
};
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number.\n";
    }
}

string readWord(const string& prompt) {
    string s;
    cout << prompt;
    cin >> s;
    return s;
}

int main() {
    LaundryManager man;
    
    while (true) {
        cout <<"\nWELCOME TO FAI'S LAUNDRY <3\n";
        cout << "What do you wanna do?";
        cout << "\n=== MENU ===\n"
                  << "1. Add item\n"
                  << "2. List all items\n"
                  << "3. Process a transaction\n"
                  << "0. Exit\n";
        int choice = readInt("Choice: ");
        if (choice == 0) break;
        switch (choice) {
            case 1: {
                int type = readInt("type (1 = Wash Only, 2 = Wash and Iron): ");
                string name = readWord("Nickname / Username (Only for member): ");
                string phone = readWord("Phone: ");

                if (man.addItem(type, name, phone)) {
                    cout << "item added\n";}
                else {
                    cout << "Failed to add item (invalid type)\n";}
                break;
            }
            case 2:
                man.list();
                break;
            case 3: {
                int OrderID = readInt("Customer number? ");
                int kg = readInt("Weight? ");
                man.transaction(OrderID,kg);
                break;
            }
            default: std::cout << "Unknown choice.\n";
        }
    }
   cout << "Bye.\n";
}
