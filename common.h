#ifndef COMMON_H
#define COMMON_H
#include <string>
using namespace std;

const int MAX_USERS = 100;
const int MAX_BARBERS = 50;
const int MAX_APPOINTMENTS = 300;
const int MAX_REVIEWS = 300;
const int SERVICE_COUNT = 4;

struct User {
    int id;
    int linkedBarberId; // 0 for customers; barber profile ID for barber accounts
    string name, username, password, area;
    string role; // customer or barber
};

struct Barber {
    int id;
    string name, area, phone;
    string services[SERVICE_COUNT];
    double prices[SERVICE_COUNT];
    bool active;
};

struct Appointment {
    int id, customerId, barberId;
    string date, time;
    double price;
    bool active;
    bool completed;
};

struct Review {
    int customerId, barberId, rating;
    string comment;
};

#endif
