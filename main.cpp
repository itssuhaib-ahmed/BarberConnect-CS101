#include "User.h"
#include "Appointment.h"
#include "Review.h"
#include "Storage.h"
#include "Input.h"

#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    // Each count tracks the number of records in its array.
    User users[MAX_USERS]{};
    Barber barbers[MAX_BARBERS]{};
    Appointment appointments[MAX_APPOINTMENTS]{};
    Review reviews[MAX_REVIEWS]{};

    int userCount = 0, barberCount = 0, appointmentCount = 0, reviewCount = 0;

    // loggedIn is the index in users, or -1 when no one is signed in.
    int loggedIn = -1;

    loadData(
        users, userCount,
        barbers, barberCount,
        appointments, appointmentCount,
        reviews, reviewCount
    );

    // Display prices in whole rupees.
    cout << fixed << setprecision(0);
    cout << "Welcome to BarberConnect!\n";

    bool running = true;

    while (running) {
        int choice;

        if (loggedIn == -1) {
            // Guests can explore barbers and check availability before signing in.
            cout << "\n========== BARBERCONNECT ==========\n"
                 << "1. Register\n"
                    "2. Login\n"
                    "3. Browse barber profiles\n"
                 << "4. Search barbers by area\n"
                    "5. Compare services and prices\n"
                 << "6. Smart recommendations\n"
                    "7. Check available slots\n"
                    "8. Exit\n";

            // End the menu loop if the input stream closes.
            if (!readInt("Choose: ", choice))
                break;

            switch (choice) {
                case 1:
                    registerUser(users, userCount, barbers, barberCount);
                    break;

                case 2:
                    loggedIn = loginUser(users, userCount);
                    break;

                case 3:
                    showBarberProfiles(barbers, barberCount);
                    break;

                case 4:
                    searchBarbers(barbers, barberCount);
                    break;

                case 5:
                    compareServices(barbers, barberCount);
                    break;

                case 6:
                    recommendBarbers(barbers, barberCount);
                    break;

                case 7:
                    checkAvailableSlots(
                        barbers, barberCount,
                        appointments, appointmentCount
                    );
                    break;

                case 8:
                    running = false;
                    break;

                default:
                    cout << "Invalid choice. Please try again.\n";
            }
        } else if (users[loggedIn].role == "customer") {
            // Customers can manage their bookings and leave reviews.
            cout << "\n--- Customer Menu ---\n"
                 << "1. Browse barber profiles\n"
                    "2. Search barbers by area\n"
                    "3. Compare services/prices\n"
                 << "4. Smart recommendations\n"
                    "5. Check available slots\n"
                    "6. Book appointment\n"
                 << "7. Cancel appointment\n"
                    "8. Appointment history\n"
                    "9. Add rating/review\n"
                    "10. Logout\n";

            if (!readInt("Choose: ", choice))
                break;

            switch (choice) {
                case 1:
                    showBarberProfiles(barbers, barberCount);
                    break;

                case 2:
                    searchBarbers(barbers, barberCount);
                    break;

                case 3:
                    compareServices(barbers, barberCount);
                    break;

                case 4:
                    recommendBarbers(barbers, barberCount);
                    break;

                case 5:
                    checkAvailableSlots(
                        barbers, barberCount,
                        appointments, appointmentCount
                    );
                    break;

                case 6:
                    bookAppointment(
                        users, userCount,
                        barbers, barberCount,
                        appointments, appointmentCount,
                        loggedIn
                    );
                    break;

                // Cancellation and history both use the customer ID.
                case 7:
                    cancelAppointment(
                        appointments, appointmentCount,
                        users[loggedIn].id
                    );
                    break;

                case 8:
                    showAppointmentHistory(
                        appointments, appointmentCount,
                        users[loggedIn].id
                    );
                    break;

                case 9:
                    addReview(
                        reviews, reviewCount,
                        users, userCount,
                        barbers, barberCount,
                        loggedIn
                    );
                    break;

                case 10:
                    loggedIn = -1;
                    cout << "Logged out.\n";
                    break;

                default:
                    cout << "Invalid choice. Please try again.\n";
            }
        } else if (users[loggedIn].role == "barber") {
            // Look up appointments, earnings and reviews by barber profile ID.
            int barberId = users[loggedIn].linkedBarberId;

            cout << "\n--- Barber Menu ---\n"
                 << "1. View/manage appointments\n"
                    "2. View earnings\n"
                    "3. View customer reviews\n"
                    "4. Logout\n";

            if (!readInt("Choose: ", choice))
                break;

            switch (choice) {
                case 1:
                    manageBarberAppointments(appointments, appointmentCount, barberId);
                    break;

                case 2:
                    showBarberEarnings(appointments, appointmentCount, barberId);
                    break;

                case 3:
                    showReviews(reviews, reviewCount, barberId);
                    break;

                case 4:
                    loggedIn = -1;
                    cout << "Logged out.\n";
                    break;

                default:
                    cout << "Invalid choice. Please try again.\n";
            }
        } else {
            cout << "Invalid account role. Logging out.\n";
            loggedIn = -1;
        }

        // Save changes after each menu selection.
        saveData(
            users, userCount,
            barbers, barberCount,
            appointments, appointmentCount,
            reviews, reviewCount
        );
    }

    // This also saves the data if readInt ended the loop early.
    saveData(
        users, userCount,
        barbers, barberCount,
        appointments, appointmentCount,
        reviews, reviewCount
    );

    cout << "\nThank you for using BarberConnect!\n";

    return 0;
}
