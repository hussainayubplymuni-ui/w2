#include <iostream>
#include <string>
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

           