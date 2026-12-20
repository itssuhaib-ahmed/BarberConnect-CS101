#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include "Common.h"

void bookAppointment(User users[], int userCount, Barber barbers[], int barberCount, Appointment appointments[], int &appointmentCount, int loggedInIndex);
//declaring arry for multiple works

void cancelAppointment(Appointment appointments[], int appointmentCount, int customerId);



void checkAvailableSlots(Barber barbers[], int barberCount, Appointment appointments[], int appointmentCount);

void manageBarberAppointments(Appointment appointments[], int appointmentCount, int barberId);

void showAppointmentHistory(Appointment appointments[], int appointmentCount, int customerId);


int estimateWaitingTime(Appointment appointments[], int appointmentCount, int barberId, const string &date, const string &time);
#endif
