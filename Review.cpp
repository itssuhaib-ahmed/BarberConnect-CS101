#include "Review.h"
#include "Input.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

void addReview(Review reviews[], int &reviewCount,
               User users[], int userCount,
               Barber barbers[], int barberCount, int loggedInIndex) {
    if (loggedInIndex < 0 || loggedInIndex >= userCount ||
        users[loggedInIndex].role != "customer") {
        cout << "Only customers can submit reviews.\n";
        return;
    }

    if (reviewCount >= MAX_REVIEWS) {
        cout << "Review limit reached.\n";
        return;
    }

    int barberId, rating;
    string comment;

    if (!readInt("Barber ID: ", barberId))
        return;

    // Check that the ID belongs to an active barber.
    bool exists = false;
    for (int i = 0; i < barberCount; i++)
        if (barbers[i].id == barberId && barbers[i].active)
            exists = true;

    if (!exists) {
        cout << "Barber not found.\n";
        return;
    }

    if (!readInt("Rating (1 to 5): ", rating))
        return;

    if (rating < 1 || rating > 5) {
        cout << "Rating must be from 1 to 5.\n";
        return;
    }

    if (!readLine("Your review: ", comment))
        return;

    reviews[reviewCount++] = {users[loggedInIndex].id, barberId, rating, comment};
    cout << "Thank you for your feedback.\n";
}

void showReviews(Review reviews[], int reviewCount, int barberId) {
    int total = 0, count = 0;

    for (int i = 0; i < reviewCount; i++)
        if (reviews[i].barberId == barberId) {
            cout << reviews[i].rating << "/5 - " << reviews[i].comment << "\n";
            total += reviews[i].rating;
            count++;
        }

    if (count == 0) {
        cout << "No reviews yet.\n";
        return;
    }

    // Show one decimal place without changing how cout displays prices.
    ostringstream average;
    average << fixed << setprecision(1) << static_cast<double>(total) / count;
    cout << "Average rating: " << average.str() << "/5\n";
}

void showBarberEarnings(Appointment appointments[], int appointmentCount, int barberId) {
    double total = 0;
    int completedCount = 0;

    // Only count completed appointments that were not cancelled.
    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].barberId == barberId &&
            appointments[i].active &&
            appointments[i].completed) {
            total += appointments[i].price;
            completedCount++;
        }

    cout << "Completed appointments: " << completedCount
         << "\nTotal earnings: Rs. " << total << "\n";
}
