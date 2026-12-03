#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iterator>
using namespace std;
class Vehicle {
private:
    string make;
    string model;
    int year;
public:
  virtual void inputData() {
        cout << "Enter Company Name: ";
        cin >> make;

        cout << "Enter Model: ";
        cin >> model;

        cout << "Enter Year: ";
        cin >> year;
    }
    virtual void display() {
        cout << "Make: " << make << endl;
        cout << "Model: " << model << endl;
        cout << "Year: " << year << endl;
    }

    virtual double calculateTax() = 0;

    virtual ~Vehicle() {}
};
class Car : public Vehicle {
private:
    int numDoor;

public:
    void inputData() override {
        Vehicle::inputData();

        cout << "Enter Number of Doors: ";
        cin >> numDoor;
    }

    void display() override {
        Vehicle::display();

        cout << "Doors: " << numDoor << endl;
    }

    double calculateTax() override {
        return 5000 + (500 * numDoor);
    }
};
class ToyotaCar : public Car {
private:
    string trimLevel;

public:
    void inputData() override {
        Car::inputData();

        cout << "Enter Trim Level: ";
        cin >> trimLevel;
    }

    void display() override {
        Car::display();

        cout << "Trim Level: " << trimLevel << endl;
    }

    double calculateTax() override {
        return Car::calculateTax();
    }
};

class Bike : public Vehicle {
private:
    int engineCC;

public:
    void inputData() override {
        Vehicle::inputData();

        cout << "Enter Engine CC: ";
        cin >> engineCC;
    }

    void display() override {
        Vehicle::display();

        cout << "Engine CC: " << engineCC << endl;
    }

    double calculateTax() override {
        return 20 * engineCC;
    }
};

class Truck : public Vehicle {
private:
    int loadCapacity;

public:
    void inputData() override {
        Vehicle::inputData();

        cout << "Enter Load Capacity: ";
        cin >> loadCapacity;
    }

    void display() override {
        Vehicle::display();

        cout << "Load Capacity: " << loadCapacity << endl;
    }

    double calculateTax() override {
        return 100 * loadCapacity;
    }
};

void runOOP() {

    Car car;
    Bike bike;
    Truck truck;

    Vehicle* vehicles[3] = {&car, &bike, &truck};

    // Input vehicle information
    for (int i = 0; i < 3; i++) {
        cout << "\n------ Enter Vehicle Information ------\n";
        vehicles[i]->inputData();
    }

    // Display vehicle information
    for (int i = 0; i < 3; i++) {
        cout << "\n------ Vehicle Information -------\n";
        vehicles[i]->display();
    }

    // Calculate individual and total tax
    double totalTax = 0;

    cout << "\n-------Vehicle Tax Details ------\n";

    for (int i = 0; i < 3; i++) {
        double tax = vehicles[i]->calculateTax();

        cout << "Vehicle " << i + 1
             << " Tax: " << tax << endl;

        totalTax += tax;
    }

    cout << "\nTotal Tax: " << totalTax << endl;
}



// ================= FP PART =================

// holds the details of one vehicle
struct VehicleData {
    string type;
    string company;
    string model;
    int year;
    int extra;   // doors for car and  cc for bike and capacity for truck
};

// tax functions (they only use the input nd nothing else)
double carTax(int doors) {
    return 5000 + 500 * doors;
}

double bikeTax(int cc) {
    return 20 * cc;
}

double truckTax(int capacity) {
    return 100 * capacity;

}


void runFP() {
    vector<VehicleData> vehicles;
    int count;

    cout << "How many vehicles? ";
    cin >> count;

    // take input for each vehicle
    for (int i = 0; i < count; i++) {
        VehicleData v;

        cout << "\nVehicle " << i + 1 << endl;
        cout << "Type (Car/Bike/Truck): ";
        cin >> v.type;
        cout << "Company: ";
        cin >> v.company;
        cout << "Model: ";
        cin >> v.model;
        cout << "Year: ";
        cin >> v.year;

        // ask the right question for the type
        if (v.type == "Car")
            cout << "Number of doors: ";
        else if (v.type == "Bike")
            cout << "Engine cc: ";
        else
            cout << "Load capacity: ";

        cin >> v.extra;
        vehicles.push_back(v);
    }
    // map - work out tax for every vehicle
    vector<double> taxes;
    transform(vehicles.begin(), vehicles.end(), back_inserter(taxes),
              [](const VehicleData& v) {
                  if (v.type == "Car")
                      return carTax(v.extra);
                  else if (v.type == "Bike")
                      return bikeTax(v.extra);
                  else
                      return truckTax(v.extra);
              });

    cout << "\n----- Tax for each vehicle -----\n";
    for (size_t i = 0; i < taxes.size(); i++) {
        cout << "Vehicle " << i + 1 << " (" << vehicles[i].type << "): "
             << taxes[i] << endl;
    }

    // reduce - add all taxes together
    double total = accumulate(taxes.begin(), taxes.end(), 0.0);
    cout << "\nTotal tax: " << total << endl;

    // filter - keep only taxes over 10000
    vector<double> bigTaxes;
    copy_if(taxes.begin(), taxes.end(), back_inserter(bigTaxes),
            [](double t) { return t > 10000; });

    cout << "\nTaxes over 10000:\n";
    for (double t : bigTaxes) {
        cout << t << endl;
    }
}

int main() {
    runOOP();
    runFP();
    return 0;
}


