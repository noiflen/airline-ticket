#include "Ticket.h"
#include <iomanip>
using namespace std;

Ticket::Ticket() : flightNumber(""), destination(""), price(0.0), availableSeats(0) {}

Ticket::Ticket(string flight, string city, double cost, int seats)
    : flightNumber(flight), destination(city), price(cost), availableSeats(seats) {
}

istream& operator>>(istream& in, Ticket& ticket) {
    in >> ticket.flightNumber >> ticket.destination >> ticket.price >> ticket.availableSeats;
    return in;
}

ostream& operator<<(ostream& out, const Ticket& ticket) {
    out << "Рейс " << ticket.flightNumber
        << " -> " << ticket.destination
        << " | Цена: " << fixed << setprecision(0) << ticket.price << " руб."
        << " | Мест: " << ticket.availableSeats;
    return out;
}