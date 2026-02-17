#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "Ticket.h"
using namespace std;
void sortByPrice(vector<Ticket>& tickets) {
    int n = tickets.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tickets[j].getPrice() < tickets[j + 1].getPrice()) {
                swap(tickets[j], tickets[j + 1]);
            }
        }
    }
}
void sortByDestination(vector<Ticket>& tickets) {
    int n = tickets.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tickets[j].getDestination() > tickets[j + 1].getDestination()) {
                swap(tickets[j], tickets[j + 1]);
            }
        }
    }
}
void showAllTickets(const vector<Ticket>& tickets) {
    if (tickets.empty()) {
        cout << "Список билетов пуст" << endl;
        return;
    }
    for (size_t i = 0; i < tickets.size(); i++) {
        cout << i + 1 << ". " << tickets[i] << endl;
    }
}

void searchByCity(const vector<Ticket>& tickets, string city) {
    bool found = false;
    for (const auto& ticket : tickets) {
        if (ticket.getDestination() == city) {
            cout << ticket << endl;
            found = true;
        }
    }
    if (!found) cout << "Рейсов в " << city << " не найдено" << endl;
}
void searchByFlight(const vector<Ticket>& tickets, string flight) {
    bool found = false;
    for (const auto& ticket : tickets) {
        if (ticket.getFlightNumber() == flight) {
            cout << ticket << endl;
            found = true;
        }
    }
    if (!found) cout << "Рейс " << flight << " не найден" << endl;
}

int main() {
    vector<Ticket> tickets;
    setlocale(LC_ALL, "ru");
    ifstream inputFile("tickets.txt");
    if (inputFile.is_open()) {
        Ticket ticket;
        while (inputFile >> ticket) {
            tickets.push_back(ticket);
        }
        inputFile.close();
        cout << "Загружено " << tickets.size() << " рейсов из файла" << endl;
    }
    else {
        cout << "Файл tickets.txt не найден. Будет создан новый список." << endl;
    }
    int choice;
    do {
        cout << "\n===== СИСТЕМА АВИАБИЛЕТОВ =====" << endl;
        cout << "1. Показать все рейсы" << endl;
        cout << "2. Добавить новый рейс" << endl;
        cout << "3. Найти рейсы по городу" << endl;
        cout << "4. Найти рейс по номеру" << endl;
        cout << "5. Сортировать по цене (дорогие , дешёвые)" << endl;
        cout << "6. Сортировать по городу (А , Я)" << endl;
        cout << "0. Выйти" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            showAllTickets(tickets);
            break;

        case 2: {
            string flight, city;
            double cost;
            int seats;
            cout << "\nНомер рейса: "; cin >> flight;
            cout << "Город назначения: "; cin >> city;
            cout << "Цена (руб.): "; cin >> cost;
            cout << "Свободные места: "; cin >> seats;
            tickets.push_back(Ticket(flight, city, cost, seats));
            cout << "Рейс добавлен!" << endl;
            break;
        }

        case 3: {
            string city;
            cout << "\nГород назначения: "; cin >> city;
            searchByCity(tickets, city);
            break;
        }

        case 4: {
            string flight;
            cout << "\nНомер рейса: "; cin >> flight;
            searchByFlight(tickets, flight);
            break;
        }

        case 5: {
            vector<Ticket> sorted = tickets;
            sortByPrice(sorted);
            cout << "\nРейсы от дорогих к дешёвым:" << endl;
            showAllTickets(sorted);
            break;
        }

        case 6: {
            vector<Ticket> sorted = tickets;
            sortByDestination(sorted);
            cout << "\nРейсы по алфавиту городов:" << endl;
            showAllTickets(sorted);
            break;
        }

        case 0:
            cout << "\nДо свидания!" << endl;
            break;

        default:
            cout << "\nНеверный выбор. Попробуйте ещё раз." << endl;
        }

        if (choice != 0) {
            cout << "\nНажмите Enter для продолжения...";
            cin.ignore();
            cin.get();
        }

    } while (choice != 0);

    return 0;
}