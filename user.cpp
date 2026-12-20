#include "User.h"
#include "Input.h"
#include <iostream>
#include <iomanip>
#include <cctype>

using namespace std;

static bool equalsIgnoreCase(const string &a, const string &b) {
    if (a.size() != b.size())
        return false;

    for (size_t i = 0; i < a.size(); i++)
        if (tolower(static_cast<unsigned char>(a[i])) !=
            tolower(static_cast<unsigned char>(b[i])))
            return false;

    return true;
}

// Use the highest ID in each list to find the next available ID.
static int nextUserId(User users[], int userCount) {
    int maxId = 0;

    for (int i = 0; i < userCount; i++)
        if (users[i].id > maxId)
            maxId = users[i].id;

    return maxId + 1;
}

static int nextBarberId(Barber barbers[], int barberCount) {
    int maxId = 0;

    for (int i = 0; i < barberCount; i++)
        if (barbers[i].id > maxId)
            maxId = barbers[i].id;

    return maxId + 1;
}

void registerUser(User users[], int &userCount, Barber barbers[], int &barberCount) {
    if (userCount >= MAX_USERS) {
        cout << "User limit reached.\n";
        return;
    }

    User u{};
    u.id = nextUserId(users, userCount);
    u.linkedBarberId = 0;

    cout << "\n--- Create Account ---\n";

    if (!readField("Full name: ", u.name))
        return;
    if (!readField("Username: ", u.username))
        return;

    for (int i = 0; i < userCount; i++) {
        if (users[i].username == u.username) {
            cout << "Username already exists.\n";
            return;
        }
    }

    if (!readField("Password: ", u.password))
        return;
    if (!readField("Your area/city: ", u.area))
        return;

    int choice;
    if (!readInt("Account type (1 Customer, 2 Barber): ", choice))
        return;

    if (choice == 2) {
        if (barberCount >= MAX_BARBERS) {
            cout << "Barber limit reached.\n";
            return;
        }

        // A barber needs a profile as well as a user account.
        u.role = "barber";
        Barber b{};
        b.id = nextBarberId(barbers, barberCount);
        b.name = u.name;
        b.area = u.area;
        b.active = true;

        if (!readField("Contact number: ", b.phone))
            return;

        const string defaults[SERVICE_COUNT] = {
            "Haircut", "Beard Trim", "Hair Styling", "Facial"
        };

        for (int i = 0; i < SERVICE_COUNT; i++) {
            b.services[i] = defaults[i];
            if (!readPrice("Price for " + defaults[i] + ": ", b.prices[i]))
                return;
        }

        u.linkedBarberId = b.id;
        barbers[barberCount++] = b;
    } else if (choice == 1)
        u.role = "customer";
    else {
        cout << "Invalid account type.\n";
        return;
    }

    users[userCount++] = u;
    cout << "Account created successfully. Your user ID is " << u.id << ".\n";
}

// Return the user's position in the array, or -1 if login fails.
int loginUser(User users[], int userCount) {
    string username, password;

    if (!readLine("Username: ", username))
        return -1;
    if (!readLine("Password: ", password))
        return -1;

    for (int i = 0; i < userCount; i++) {
        if (users[i].username == username && users[i].password == password) {
            cout << "Welcome, " << users[i].name << "!\n";
            return i;
        }
    }

    cout << "Incorrect username or password.\n";
    return -1;
}

void showBarberProfiles(Barber barbers[], int barberCount) {
    bool any = false;

    for (int i = 0; i < barberCount; i++) {
        Barber *b = &barbers[i]; // Point to the current barber's profile.
        if (!b->active)
            continue;

        cout << "\nID: " << b->id << " | " << b->name
             << " | Area: " << b->area << " | Phone: " << b->phone << "\n";

        for (int j = 0; j < SERVICE_COUNT; j++)
            cout << "  " << b->services[j] << ": Rs. " << b->prices[j] << "\n";

        any = true;
    }

    if (!any)
        cout << "No barber profiles are available.\n";
}

void searchBarbers(Barber barbers[], int barberCount) {
    string area;
    if (!readLine("Enter area/city to search: ", area))
        return;

    bool found = false;

    for (int i = 0; i < barberCount; i++) {
        if (barbers[i].active && equalsIgnoreCase(barbers[i].area, area)) {
            cout << "ID: " << barbers[i].id << " | " << barbers[i].name
                 << " | " << barbers[i].area << "\n";
            found = true;
        }
    }

    if (!found)
        cout << "No barbers found in that area. Try another spelling or area.\n";
}

void compareServices(Barber barbers[], int barberCount) {
    // Use the first active barber's service names as column headings.
    int firstActive = -1;
    for (int i = 0; i < barberCount; i++)
        if (barbers[i].active) {
            firstActive = i;
            break;
        }

    if (firstActive == -1) {
        cout << "No barber data available.\n";
        return;
    }

    // Each row is a barber and each column is a service.
    double priceTable[MAX_BARBERS][SERVICE_COUNT] = {};

    for (int i = 0; i < barberCount; i++)
        for (int j = 0; j < SERVICE_COUNT; j++)
            priceTable[i][j] = barbers[i].prices[j];

    cout << "\nService comparison (prices in PKR)\n";
    cout << left << setw(22) << "Barber" << setw(18) << "Area";

    for (int j = 0; j < SERVICE_COUNT; j++)
        cout << setw(14) << barbers[firstActive].services[j];

    cout << "\n";

    for (int i = 0; i < barberCount; i++)
        if (barbers[i].active) {
            cout << setw(22) << barbers[i].name << setw(18) << barbers[i].area;

            for (int j = 0; j < SERVICE_COUNT; j++)
                cout << setw(14) << priceTable[i][j];

            cout << "\n";
        }

    cout << right; // Restore right alignment for later output.
}

int countBarbersInArea(Barber barbers[], int count, const string &area, int index) {
    if (index >= count)
        return 0;

    // Count this barber if they match, then check the rest of the list.
    int current = (barbers[index].active && equalsIgnoreCase(barbers[index].area, area))
                      ? 1 : 0;

    return current + countBarbersInArea(barbers, count, area, index + 1);
}

void recommendBarbers(Barber barbers[], int barberCount) {
    string area;
    double budget;

    if (!readLine("Preferred area: ", area))
        return;
    if (!readPrice("Maximum budget for a haircut (PKR): ", budget))
        return;

    bool found = false;
    cout << "Barbers in this area: " << countBarbersInArea(barbers, barberCount, area) << "\n";
    cout << "Recommended barbers (area match and haircut within budget):\n";

    // The first price in each barber's list is for a haircut.
    for (int i = 0; i < barberCount; i++) {
        if (barbers[i].active &&
            equalsIgnoreCase(barbers[i].area, area) &&
            barbers[i].prices[0] <= budget) {
            cout << barbers[i].id << ". " << barbers[i].name
                 << " - Haircut: Rs. " << barbers[i].prices[0] << "\n";
            found = true;
        }
    }

    if (!found)
        cout << "No exact match. Try a higher budget or another area.\n";
}

