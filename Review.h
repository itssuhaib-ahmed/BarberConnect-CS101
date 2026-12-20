#ifndef REVIEW_H
#define REVIEW_H
#include "Common.h"
 
// void functions for reviews in int data type

void addReview(Review reviews[], int &reviewCount, User users[], int userCount, Barber barbers[], int barberCount, int loggedInIndex);

 void showReviews(Review reviews[], int reviewCount, int barberId);

  void showBarberEarnings(Appointment appointments[], int appointmentCount, int barberId);
#endif
