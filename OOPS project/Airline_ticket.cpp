#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

// ===================== CLASS Flight =====================
class Flight {
protected:
    string flightNo;
    string destination;
    int seats;
    float price;

public:
    // Constructor
    Flight(string fno = "", string dest = "", int s = 0, float p = 0.0f)
        : flightNo(fno), destination(dest), seats(s), price(p) {}

    // Destructor
    ~Flight() {}

    // Getter for flight number
    string getFlightNo() const { return flightNo; }

    // Display flight details
    virtual void display() const {
        cout << "\nFlight No: " << flightNo
             << "\nDestination: " << destination
             << "\nSeats: " << seats
             << "\nPrice: " << price << "\n";
    }

    // Virtual function for polymorphism
    virtual float calculateFare(int qty) const {
        return qty * price;
    }
};

// ===================== CLASS InternationalFlight (Inheritance + Polymorphism) =====================
class InternationalFlight : public Flight {
    float tax;

public:
    InternationalFlight(string fno = "", string dest = "", int s = 0, float p = 0.0f, float t = 0.0f)
        : Flight(fno, dest, s, p), tax(t) {}

    float calculateFare(int qty) const override {
        return qty * (price + tax);
    }

    void display() const override {
        cout << "\n[International Flight]";
        Flight::display();
        cout << "Tax: " << tax << "\n";
    }
};

// ===================== CLASS Passenger =====================
class Passenger {
    string name;
    int age;

public:
    Passenger(string n = "", int a = 0) : name(n), age(a) {}
    void display() const {
        cout << "Passenger Name: " << name << "\nAge: " << age << "\n";
    }
};

// ===================== CLASS Booking (Operator Overloading + Static Members) =====================
class Booking {
    const Flight* flight;
    Passenger* passenger;
    int qty;
    float totalFare;

public:
    static int bookingCount; // Static Member

    Booking(const Flight* f = nullptr, Passenger* p = nullptr, int q = 0)
        : flight(f), passenger(p), qty(q) {
        totalFare = (f) ? f->calculateFare(q) : 0;
        bookingCount++;
    }

    // Operator Overloading: '+'
    Booking operator+(const Booking& b) const {
        Booking temp;
        temp.totalFare = this->totalFare + b.totalFare;
        return temp;
    }

    void display() const {
        cout << "\n===== Booking Details =====\n";
        passenger->display();
        flight->display();
        cout << "Tickets: " << qty << "\nTotal Fare: " << totalFare << "\n";
    }

    static void showBookingCount() {
        cout << "\nTotal Bookings: " << bookingCount << "\n";
    }
};

int Booking::bookingCount = 0;

// ===================== CLASS BookingSystem (Exception, File, Dynamic Memory) =====================
class BookingSystem {
    vector<Flight*> flights;

public:
    BookingSystem() {}
    ~BookingSystem() {
        for (auto f : flights)
            delete f;
    }

    // Function Overloading
    void addFlight(const Flight& f) {
        flights.push_back(new Flight(f));
    }

    void addFlight(const InternationalFlight& f) {
        flights.push_back(new InternationalFlight(f));
    }

    void showFlights() const {
        cout << "\nAvailable Flights:\n";
        for (auto f : flights)
            f->display();
    }

    void bookTicket() {
        try {
            string fno;
            cout << "\nEnter Flight No to book: ";
            cin >> fno;

            Flight* selected = nullptr;
            for (auto f : flights) {
                if (f->getFlightNo() == fno) { // ✅ FIXED: use getter instead of protected access
                    selected = f;
                    break;
                }
            }

            if (!selected)
                throw runtime_error("Flight not found!");

            string name;
            int age, qty;
            cout << "Enter Passenger Name: ";
            cin >> name;
            cout << "Enter Age: ";
            cin >> age;
            cout << "Enter No. of Tickets: ";
            cin >> qty;

            Passenger* p = new Passenger(name, age);
            Booking b(selected, p, qty);

            // Save booking to file
            ofstream fout("bookings.txt", ios::app);
            fout << name << " " << fno << " " << qty << "\n";
            fout.close();

            b.display();
            Booking::showBookingCount();

            delete p;
        }
        catch (exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
};

// ===================== TEMPLATE FUNCTION =====================
template <class T>
T addValue(T a, T b) {
    return a + b;
}

// ===================== MAIN FUNCTION =====================
int main() {
    BookingSystem system;

    Flight f1("AI101", "Delhi", 100, 4500);
    InternationalFlight f2("IN202", "Dubai", 50, 15000, 2500);

    system.addFlight(f1);
    system.addFlight(f2);

    system.showFlights();
    system.bookTicket();

    cout << "\nExample Template Output: " << addValue(10, 20) << endl;

    return 0;
}
