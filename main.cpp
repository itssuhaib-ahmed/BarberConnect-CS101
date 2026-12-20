#include "User.h"
#include "Appointment.h"
#include "Review.h"
#include "Storage.h"
#include "Input.h"
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    User users[MAX_USERS]{};
    Barber barbers[MAX_BARBERS]{};
    Appointment appointments[MAX_APPOINTMENTS]{};
    Review reviews[MAX_REVIEWS]{};
    int userCount = 0, barberCount = 0, appointmentCount = 0, reviewCount = 0;
    int loggedIn = -1;

    loadData(users, userCount, barbers, barberCount, appointments, appointmentCount, reviews, reviewCount);
    cout << fixed << setprecision(0); // show all prices as whole rupees, e.g. Rs. 1500
    cout << "Welcome to BarberConnect!\n";

    bool running = true;
    while (running) {
        int choice;
        if (loggedIn == -1) {
            cout << "\n========== BARBERCONNECT ==========\n"
                 << "1. Register\n2. Login\n3. Browse barber profiles\n"
                 << "4. Search barbers by area\n5. Compare services and prices\n"
                 << "6. Smart recommendations\n7. Check available slots\n8. Exit\n";
            if (!readInt("Choose: ", choice)) break; // input ended: stop instead of looping forever
            switch (choice) {
                case 1: registerUser(users, userCount, barbers, barberCount); break;
                case 2: loggedIn = loginUser(users, userCount); break;
                case 3: showBarberProfiles(barbers, barberCount); break;
                case 4: searchBarbers(barbers, barberCount); break;
                case 5: compareServices(barbers, barberCount); break;
                case 6: recommendBarbers(barbers, barberCount); break;
                case 7: checkAvailableSlots(barbers, barberCount, appointments, appointmentCount); break;
                case 8: running = false; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
        } else if (users[loggedIn].role == "customer") {
            cout << "\n--- Customer Menu ---\n"
                 << "1. Browse barber profiles\n2. Search barbers by area\n3. Compare services/prices\n"
                 << "4. Smart recommendations\n5. Check available slots\n6. Book appointment\n"
                 << "7. Cancel appointment\n8. Appointment history\n9. Add rating/review\n10. Logout\n";
            if (!readInt("Choose: ", choice)) break;
            switch (choice) {
                case 1: showBarberProfiles(barbers, barberCount); break;
                case 2: searchBarbers(barbers, barberCount); break;
                case 3: compareServices(barbers, barberCount); break;
                case 4: recommendBarbers(barbers, barberCount); break;
                case 5: checkAvailableSlots(barbers, barberCount, appointments, appointmentCount); break;
                case 6: bookAppointment(users,userCount,barbers,barberCount,appointments,appointmentCount,loggedIn); break;
                case 7: cancelAppointment(appointments,appointmentCount,users[loggedIn].id); break;
                case 8: showAppointmentHistory(appointments,appointmentCount,users[loggedIn].id); break;
                case 9: addReview(reviews,reviewCount,users,userCount,barbers,barberCount,loggedIn); break;
                case 10: loggedIn = -1; cout << "Logged out.\n"; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
        } else if (users[loggedIn].role == "barber") {
            int barberId = users[loggedIn].linkedBarberId;
            cout << "\n--- Barber Menu ---\n"
                 << "1. View/manage appointments\n2. View earnings\n3. View customer reviews\n4. Logout\n";
            if (!readInt("Choose: ", choice)) break;
            switch (choice) {
                case 1: manageBarberAppointments(appointments,appointmentCount,barberId); break;
                case 2: showBarberEarnings(appointments,appointmentCount,barberId); break;
                case 3: showReviews(reviews,reviewCount,barberId); break;
                case 4: loggedIn = -1; cout << "Logged out.\n"; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
        } else {
            cout << "Invalid account role. Logging out.\n";
            loggedIn = -1;
        }
        saveData(users,userCount,barbers,barberCount,appointments,appointmentCount,reviews,reviewCount);
    }
    saveData(users,userCount,barbers,barberCount,appointments,appointmentCount,reviews,reviewCount);
    cout << "\nThank you for using BarberConnect!\n";
    return 0;
}