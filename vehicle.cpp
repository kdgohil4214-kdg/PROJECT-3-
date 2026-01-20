
#include <iostream>
#include <string>
using namespace std;

class Vehicle
{

protected:
    int vehicleID;
    string manufacturer;
    string model;
    int year;

public:
    static int totalVehicle;

    Vehicle()
    {

        vehicleID = 0;
        manufacturer = "NA";
        model = "nA";
        year = 0;
        totalVehicle++;
    }

    Vehicle(int id, string manu, string mod, int y)
    {

        vehicleID = id;
        manufacturer = manu;
        model = mod;
        year = y;
        totalVehicle++;
    }

    virtual ~Vehicle()
    {

        totalVehicle--;
    }

    int getID()
    {
        return vehicleID;
    }

    virtual void display()
    {
        cout << "Vehicle ID: " << vehicleID << endl;
        cout << "Manufacturer: " << manufacturer << endl;
        cout << "Model: " << model << endl;
        cout << "Year: " << year << endl;
    }
};

int Vehicle::totalVehicle = 0;

class Car : public Vehicle
{

protected:
    string fueltype;

public:
    Car(int id, string manu, string mod, int y, string fuel)
        : Vehicle(id, manu, mod, y)
    {

        fueltype = fuel;
    }

    void display() override
    {

        Vehicle::display();

        cout << "Fuel type: " << fueltype << endl;
    }
};

class ElectricCar : public Car
{
protected:
    int batteryCapacity;

public:
    ElectricCar(int id, string manu, string mod, int y, string fuel, int battery)
        : Car(id, manu, mod, y, fuel)
    {
        batteryCapacity = battery;
    }

    void display() override
    {
        Car::display();
        cout << "Battery Capacity: " << batteryCapacity << " kWh" << endl;
    }
};

class SportsCar : public ElectricCar
{
    int topSpeed;

public:
    SportsCar(int id, string manu, string mod, int y, string fuel, int battery, int speed)
        : ElectricCar(id, manu, mod, y, fuel, battery)
    {
        topSpeed = speed;
    }

    void display() override
    {
        ElectricCar::display();
        cout << "Top Speed: " << topSpeed << " km/h" << endl;
    }
};

class Aircraft
{
protected:
    int flightRange;

public:
    Aircraft(int range)
    {
        flightRange = range;
    }

    void showAircraft()
    {
        cout << "Flight Range: " << flightRange << " km" << endl;
    }
};

class FlyingCar : public Car, public Aircraft
{
public:
    FlyingCar(int id, string manu, string mod, int y, string fuel, int range)
        : Car(id, manu, mod, y, fuel), Aircraft(range) {}

    void display()
    {
        Car::display();
        showAircraft();
    }
};

class Sedan : public Car
{
public:
    Sedan(int id, string manu, string mod, int y, string fuel)
        : Car(id, manu, mod, y, fuel) {}
};

class SUV : public Car
{
public:
    SUV(int id, string manu, string mod, int y, string fuel)
        : Car(id, manu, mod, y, fuel) {}
};

class VehicleRegistry
{
    Vehicle *vehicles[50];
    int count;

public:
    VehicleRegistry()
    {
        count = 0;
    }

    void addVehicle(Vehicle *v)
    {
        vehicles[count] = v;
        count++;
    }

    void displayAll()
    {
        for (int i = 0; i < count; i++)
        {
            cout << "--------------------------" << endl;
            vehicles[i]->display();
        }
    }

    void searchByID(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (vehicles[i]->getID() == id)
            {
                vehicles[i]->display();
                return;
            }
        }
        cout << "Vehicle not found!" << endl;
    }
};

int main()
{

    VehicleRegistry registry;
    int choice;

    do
    {
        cout << "\n1. Add Car" << endl;
        cout << "2. Add Electric Sports Car" << endl;
        cout << "3. View All Vehicles" << endl;
        cout << "4. Search Vehicle by ID" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            registry.addVehicle(new Car(1, "Honda", "City", 2021, "Petrol"));
        }
        else if (choice == 2)
        {
            registry.addVehicle(new SportsCar(2, "Tesla", "Roadster", 2023, "Electric", 100, 400));
        }
        else if (choice == 3)
        {
            registry.displayAll();
        }
        else if (choice == 4)
        {
            int id;
            cout << "Enter Vehicle ID: ";
            cin >> id;
            registry.searchByID(id);
        }

    } while (choice != 5);

    cout << "Total Vehicles Created: " << Vehicle::totalVehicle << endl;

    return 0;
}
