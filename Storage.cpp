#include "Storage.h"
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

// Windows text files can leave a '\r' at the end of a line.
static void stripCarriageReturn(string &s) {
    if (!s.empty() && s[s.size() - 1] == '\r')
        s.erase(s.size() - 1);
}

void loadData(User users[], int &userCount,
              Barber barbers[], int &barberCount,
              Appointment appointments[], int &appointmentCount,
              Review reviews[], int &reviewCount) {
    ifstream f;

    f.open("users.txt");
    while (userCount < MAX_USERS &&
           f >> users[userCount].id >> users[userCount].linkedBarberId) {
        User &u = users[userCount];

        // Skip the space after the IDs. A '|' separates the text fields.
        f.ignore();
        getline(f, u.name, '|');
        getline(f, u.username, '|');
        getline(f, u.password, '|');
        getline(f, u.area, '|');
        getline(f, u.role);

        // Stop before counting an incomplete record.
        if (f.fail())
            break;

        stripCarriageReturn(u.role);
        userCount++;
    }
    f.close();
    f.clear();

    f.open("barbers.txt");
    while (barberCount < MAX_BARBERS && f >> barbers[barberCount].id) {
        Barber &b = barbers[barberCount];

        f.ignore();
        getline(f, b.name, '|');
        getline(f, b.area, '|');
        getline(f, b.phone, '|');

        // Each service name is followed by its price.
        for (int j = 0; j < SERVICE_COUNT; j++) {
            getline(f, b.services[j], '|');
            f >> b.prices[j];
            f.ignore();
        }

        f >> b.active;
        f.ignore();

        if (f.fail())
            break;

        barberCount++;
    }
    f.close();
    f.clear();

    f.open("appointments.txt");
    while (appointmentCount < MAX_APPOINTMENTS && f >> appointments[appointmentCount].id) {
        Appointment &a = appointments[appointmentCount];

        f >> a.customerId >> a.barberId;
        f.ignore();
        getline(f, a.date, '|');
        getline(f, a.time, '|');
        f >> a.price >> a.active >> a.completed;
        f.ignore();

        if (f.fail())
            break;

        appointmentCount++;
    }
    f.close();
    f.clear();

    f.open("reviews.txt");
    while (reviewCount < MAX_REVIEWS &&
           f >> reviews[reviewCount].customerId
             >> reviews[reviewCount].barberId
             >> reviews[reviewCount].rating) {
        f.ignore();
        getline(f, reviews[reviewCount].comment);

        if (f.fail())
            break;

        stripCarriageReturn(reviews[reviewCount].comment);
        reviewCount++;
    }
    f.close();
}

// Write the fields in the same order that loadData reads them.
void saveData(User users[], int userCount,
              Barber barbers[], int barberCount,
              Appointment appointments[], int appointmentCount,
              Review reviews[], int reviewCount) {
    ofstream f("users.txt");
    f << fixed << setprecision(2); // Save prices with two decimal places.

    for (int i = 0; i < userCount; i++)
        f << users[i].id << ' '
          << users[i].linkedBarberId << ' '
          << users[i].name << '|'
          << users[i].username << '|'
          << users[i].password << '|'
          << users[i].area << '|'
          << users[i].role << '\n';

    f.close();
    if (!f)
        cout << "Warning: could not save user data.\n";

    f.clear();
    f.open("barbers.txt");

    for (int i = 0; i < barberCount; i++) {
        f << barbers[i].id << ' '
          << barbers[i].name << '|'
          << barbers[i].area << '|'
          << barbers[i].phone << '|';

        for (int j = 0; j < SERVICE_COUNT; j++)
            f << barbers[i].services[j] << '|' << barbers[i].prices[j] << ' ';

        f << barbers[i].active << '\n';
    }

    f.close();
    if (!f)
        cout << "Warning: could not save barber data.\n";

    f.clear();
    f.open("appointments.txt");

    for (int i = 0; i < appointmentCount; i++)
        f << appointments[i].id << ' '
          << appointments[i].customerId << ' '
          << appointments[i].barberId << ' '
          << appointments[i].date << '|'
          << appointments[i].time << '|'
          << appointments[i].price << ' '
          << appointments[i].active << ' '
          << appointments[i].completed << '\n';

    f.close();
    if (!f)
        cout << "Warning: could not save appointment data.\n";

    f.clear();
    f.open("reviews.txt");

    for (int i = 0; i < reviewCount; i++)
        f << reviews[i].customerId << ' '
          << reviews[i].barberId << ' '
          << reviews[i].rating << ' '
          << reviews[i].comment << '\n';

    f.close();
    if (!f)
        cout << "Warning: could not save review data.\n";
}
