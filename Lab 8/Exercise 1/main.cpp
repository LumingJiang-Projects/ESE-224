#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Vehicle {
protected:
    string manufacturer;
    int year;
    float price;
    float miles;

public:
    Vehicle(string m, int y, float p, float mi)
        : manufacturer(m), year(y), price(p), miles(mi) {}

    virtual ~Vehicle() {}

    float getPrice() { return price; }

    virtual string getType() = 0;
    virtual string getModel() = 0;
};

class Sedan : public Vehicle {
private:
    string model, color;
    int seats, tank;

public:
    Sedan(string m, int y, float p, float mi,
          string mo, string c, int s, int t)
        : Vehicle(m, y, p, mi),
          model(mo), color(c), seats(s), tank(t) {}

    string getType() override { return "Sedan"; }
    string getModel() override { return model; }
};

class Truck : public Vehicle {
private:
    string model;
    float maxLoad;

public:
    Truck(string m, int y, float p, float mi,
          string mo, float load)
        : Vehicle(m, y, p, mi),
          model(mo), maxLoad(load) {}

    string getType() override { return "Truck"; }
    string getModel() override { return model; }

    float getMaxLoad() { return maxLoad; }
};

class Electric : public Vehicle {
private:
    string model, color;
    int range;

public:
    Electric(string m, int y, float p, float mi,
             string mo, string c, int r)
        : Vehicle(m, y, p, mi),
          model(mo), color(c), range(r) {}

    string getType() override { return "Electric"; }
    string getModel() override { return model; }
};

int main() {
    vector<Vehicle*> db;

    db.push_back(new Sedan("Ford", 2008, 8000, 40000,
                           "Taurus", "Red", 4, 15));

    db.push_back(new Truck("Chevy", 2010, 10000, 35000,
                           "Silverado", 3000));

    db.push_back(new Truck("Ford", 2013, 12000, 50000,
                           "Explorer", 2000));

    db.push_back(new Electric("BMW", 2020, 100000, 2000,
                              "i7", "Silver", 300));

    int choice;

    while (true) {
        cout << "\nChoose operation:\n";
        cout << "1. List all vehicles\n";
        cout << "2. List by type\n";
        cout << "3. Remove a vehicle\n";
        cout << "4. Compute total price\n";
        cout << "5. Add a vehicle\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

//List All
        if (choice == 1) {
            cout << "Operation: List\nOutput:\n";
            for (auto v : db)
                cout << v->getModel() << endl;
        }

//List by type
        else if (choice == 2) {
            string type;
            cout << "Enter type: ";
            cin >> type;

            cout << "Operation: List " << type << "\nOutput:\n";
            for (auto v : db)
                if (v->getType() == type)
                    cout << v->getModel() << endl;
        }

// Remove a vehicle
        else if (choice == 3) {
            string type;
            cout << "Enter type: ";
            cin >> type;

            if (type == "Truck") {
                string model;
                float load;

                cout << "Enter model and max load: ";
                cin >> model >> load;

                cout << "Operation: Remove Truck "
                     << model << " " << (int)load << endl;

                bool found = false;
                for (int i = 0; i < db.size(); i++) {
                    if (db[i]->getType() == "Truck") {
                        Truck* t = dynamic_cast<Truck*>(db[i]);

                        if (t && t->getModel() == model &&
                            (int)t->getMaxLoad() == (int)load) {
                            delete db[i];
                            db.erase(db.begin() + i);
                            found = true;
                            break;
                        }
                    }
                }

                // LIST AFTER REMOVAL
                cout << "\nOperation: List\nOutput:\n";
                for (auto v : db)
                    cout << v->getModel() << endl;
            }
        }

// Compute total price
        else if (choice == 4) {
            float total = 0;
            for (auto v : db)
                total += v->getPrice();

            cout << "Operation: Price\nOutput: "
                 << total << endl;
        }

// Add a vehicle
        else if (choice == 5) {
            string type;
            cout << "Enter type: ";
            cin >> type;

            if (type == "Sedan") {
                string man, model, color;
                int year, seats, tank;
                float price, miles;

                cout << "Enter data: ";
                cin >> man >> year >> price >> miles
                    >> model >> color >> seats >> tank;

                db.push_back(new Sedan(man, year, price, miles,
                                       model, color, seats, tank));

                // LIST SEDAN AFTER ADD
                cout << "\nOperation: List Sedan\nOutput:\n";
                for (auto v : db)
                    if (v->getType() == "Sedan")
                        cout << v->getModel() << endl;
            }
            else if (type == "Truck") {
                string man, model;
                int year;
                float price, miles, load;

                cout << "Enter data: ";
                cin >> man >> year >> price >> miles
                    >> model >> load;

                db.push_back(new Truck(man, year, price, miles,
                                       model, load));

                // LIST TRUCK AFTER ADD
                cout << "\nOperation: List Truck\nOutput:\n";
                for (auto v : db)
                    if (v->getType() == "Truck")
                        cout << v->getModel() << endl;
            }
            else if (type == "Electric") {
                string man, model, color;
                int year, range;
                float price, miles;

                cout << "Enter data: ";
                cin >> man >> year >> price >> miles
                    >> model >> color >> range;

                db.push_back(new Electric(man, year, price, miles,
                                          model, color, range));

                // LIST ELECTRIC AFTER ADD
                cout << "\nOperation: List Electric\nOutput:\n";
                for (auto v : db)
                    if (v->getType() == "Electric")
                        cout << v->getModel() << endl;
            }
        }

        else if (choice == 6) {
            break;
        }
    }

    // cleanup
    for (auto v : db)
        delete v;

    return 0;
}