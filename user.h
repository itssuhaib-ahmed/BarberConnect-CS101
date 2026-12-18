#ifndef USER_H
#define USER_H
#include "Common.h"

void registerUser(User users[], int &userCount, Barber barbers[], int &barberCount);
int loginUser(User users[], int userCount);
void searchBarbers(Barber barbers[], int barberCount);
void compareServices(Barber barbers[], int barberCount);
void recommendBarbers(Barber barbers[], int barberCount);
void showBarberProfiles(Barber barbers[], int barberCount);
int countBarbersInArea(Barber barbers[], int count, const string &area, int index = 0);

#endif
