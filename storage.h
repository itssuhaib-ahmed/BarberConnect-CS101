#ifndef STORAGE_H
#define STORAGE_H

#include "Common.h"

// Load the records and update the count for each array.
void loadData(
    User users[], int &userCount,
    Barber barbers[], int &barberCount,
    Appointment appointments[], int &appointmentCount,
    Review reviews[], int &reviewCount
);

// Each count tells saveData how many records to save from that array.
void saveData(
    User users[], int userCount,
    Barber barbers[], int barberCount,
    Appointment appointments[], int appointmentCount,
    Review reviews[], int reviewCount
);

#endif
