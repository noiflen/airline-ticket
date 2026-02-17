#pragma once
#include <string>
#include <iostream>

using namespace std;

class Ticket {
private:
    string flightNumber;
    string destination;
    double price;
    int availableSeats;

public:
    Ticket();
    Ticket(string flight, string city, double cost, int seats);

    string getFlightNumber() const { return flightNumber; }
    string getDestination() const { return destination; }
    double getPrice() const { return price; }
    int getAvailableSeats() const { return availableSeats; }

    friend istream& operator>>(istream& in, Ticket& ticket);
    friend ostream& operator<<(ostream& out, const Ticket& ticket);
};
