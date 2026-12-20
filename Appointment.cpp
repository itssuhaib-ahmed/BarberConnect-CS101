#include "Appointment.h"
#include "Input.h"
#include <iostream>

using namespace std;

const int SLOT_COUNT = 8;
const string SLOTS[SLOT_COUNT] = {
    "09:00", "10:00", "11:00", "12:00",
    "14:00", "15:00", "16:00", "17:00"
};

// Return -1 if no active barber has this ID.
static int findBarberIndex(Barber barbers[], int count, int id) {
    for (int i = 0; i < count; i++)
        if (barbers[i].id == id && barbers[i].active)
            return i;

    return -1;
}

static bool isSlotTaken(Appointment appointments[], int appointmentCount,
                        int barberId, const string &date, const string &time) {
    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].active &&
            appointments[i].barberId == barberId &&
            appointments[i].date == date &&
            appointments[i].time == time)
            return true;

    return false;
}

int estimateWaitingTime(Appointment appointments[], int appointmentCount,
                        int barberId, const string &date, const string &time) {
    int waiting = 0;

    // Count earlier bookings this barber still has to finish that day.
    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].active &&
            !appointments[i].completed &&
            appointments[i].barberId == barberId &&
            appointments[i].date == date &&
            appointments[i].time < time)
            waiting++;

    return waiting * 30; // Allow 30 minutes per booking.
}

void checkAvailableSlots(Barber barbers[], int barberCount,
                         Appointment appointments[], int appointmentCount) {
    int id;
    string date;

    if (!readInt("Barber ID: ", id))
        return;

    if (findBarberIndex(barbers, barberCount, id) == -1) {
        cout << "Barber not found.\n";
        return;
    }

    if (!readDate("Date (YYYY-MM-DD): ", date))
        return;

    cout << "Available slots for " << date << ":\n";
    bool any = false;

    for (int s = 0; s < SLOT_COUNT; s++) {
        if (!isSlotTaken(appointments, appointmentCount, id, date, SLOTS[s])) {
            cout << SLOTS[s] << "  ";
            any = true;
        }
    }

    if (!any)
        cout << "No slots available";

    cout << "\n";
}

void bookAppointment(User users[], int userCount,
                     Barber barbers[], int barberCount,
                     Appointment appointments[], int &appointmentCount,
                     int loggedInIndex) {
    if (loggedInIndex < 0 || loggedInIndex >= userCount ||
        users[loggedInIndex].role != "customer") {
        cout << "Only customers can book.\n";
        return;
    }

    if (appointmentCount >= MAX_APPOINTMENTS) {
        cout << "Appointment limit reached.\n";
        return;
    }

    // Check the barber and date before asking for a time.
    int barberId;
    string date, time;

    if (!readInt("Barber ID: ", barberId))
        return;

    int bi = findBarberIndex(barbers, barberCount, barberId);
    if (bi == -1) {
        cout << "Barber not found.\n";
        return;
    }

    if (!readDate("Date (YYYY-MM-DD): ", date))
        return;

    if (date < todayDate()) {
        cout << "You cannot book an appointment in the past.\n";
        return;
    }

    cout << "Available times:";
    for (int s = 0; s < SLOT_COUNT; s++)
        cout << (s == 0 ? " " : ", ") << SLOTS[s];
    cout << "\n";

    if (!readLine("Choose time (HH:MM): ", time))
        return;

    // The time must be on the list and free for this barber.
    bool valid = false;
    for (int s = 0; s < SLOT_COUNT; s++)
        if (SLOTS[s] == time)
            valid = true;

    if (!valid) {
        cout << "Invalid time slot.\n";
        return;
    }

    if (isSlotTaken(appointments, appointmentCount, barberId, date, time)) {
        cout << "That slot is already booked.\n";
        return;
    }

    int service;
    if (!readInt("Select service: 1 Haircut, 2 Beard Trim, 3 Hair Styling, 4 Facial: ", service))
        return;

    if (service < 1 || service > SERVICE_COUNT) {
        cout << "Invalid service.\n";
        return;
    }

    // Use the next ID after the highest existing booking ID.
    Appointment a{};
    int maxId = 0;

    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].id > maxId)
            maxId = appointments[i].id;

    a.id = maxId + 1;
    a.customerId = users[loggedInIndex].id;
    a.barberId = barberId;
    a.date = date;
    a.time = time;
    a.price = barbers[bi].prices[service - 1];
    a.active = true;
    a.completed = false;

    appointments[appointmentCount++] = a;

    cout << "Appointment booked! Booking ID: " << a.id
         << ". Price: Rs. " << a.price << "\n";

    // Leave the new booking out of the waiting time estimate.
    cout << "Estimated waiting time before your slot: "
         << estimateWaitingTime(appointments, appointmentCount - 1, barberId, date, time)
         << " minutes.\n";
}

void cancelAppointment(Appointment appointments[], int appointmentCount, int customerId) {
    int id;
    if (!readInt("Enter booking ID to cancel: ", id))
        return;

    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].id == id &&
            appointments[i].customerId == customerId &&
            appointments[i].active) {
            if (appointments[i].completed) {
                cout << "Completed appointments cannot be cancelled.\n";
                return;
            }

            // Keep the cancelled booking in the customer's history.
            appointments[i].active = false;
            cout << "Appointment cancelled.\n";
            return;
        }

    cout << "Active appointment not found for your account.\n";
}

void manageBarberAppointments(Appointment appointments[], int appointmentCount, int barberId) {
    bool found = false;
    cout << "\nYour appointments:\n";

    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].barberId == barberId && appointments[i].active) {
            cout << "Booking " << appointments[i].id
                 << " | Customer ID " << appointments[i].customerId << " | "
                 << appointments[i].date << " " << appointments[i].time
                 << " | Rs. " << appointments[i].price
                 << (appointments[i].completed ? " | Completed" : " | Pending") << "\n";

            found = true;
        }

    if (!found) {
        cout << "No active appointments.\n";
        return;
    }

    int id;
    if (!readInt("Enter booking ID to mark completed (0 to skip): ", id))
        return;

    if (id == 0)
        return;

    // Only update an active booking that belongs to this barber.
    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].id == id &&
            appointments[i].barberId == barberId &&
            appointments[i].active) {
            if (appointments[i].completed) {
                cout << "That appointment is already completed.\n";
                return;
            }

            appointments[i].completed = true;
            cout << "Appointment marked completed.\n";
            return;
        }

    cout << "Booking not found.\n";
}

void showAppointmentHistory(Appointment appointments[], int appointmentCount, int customerId) {
    bool found = false;

    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].customerId == customerId) {
            cout << "Booking " << appointments[i].id
                 << " | Barber ID " << appointments[i].barberId << " | "
                 << appointments[i].date << " " << appointments[i].time
                 << " | Rs. " << appointments[i].price
                 << (appointments[i].active
                         ? (appointments[i].completed ? " | Completed" : " | Active")
                         : " | Cancelled")
                 << "\n";

            found = true;
        }

    if (!found)
        cout << "No appointment history.\n";
}