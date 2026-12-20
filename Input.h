#ifndef INPUT_H
#define INPUT_H
// Safe console input helpers shared by all modules.
// Every value is read as a whole line, so cin never gets stuck in a failed
// state and there is no leftover newline to clean up with cin.ignore().
// Each helper returns false only when input has ended (EOF / Ctrl+Z / Ctrl+D).
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <ctime>
using namespace std;

inline bool readLine(const string &prompt, string &value) {
    cout << prompt;
    if (!getline(cin, value)) { value.clear(); return false; }
    if (!value.empty() && value[value.size() - 1] == '\r') value.erase(value.size() - 1); // Windows line endings
    return true;
}

inline bool readInt(const string &prompt, int &value) {
    string line;
    while (readLine(prompt, line)) {
        istringstream in(line);
        char extra;
        if (in >> value && !(in >> extra)) return true;
        cout << "Please enter a whole number.\n";
    }
    return false;
}

inline bool readPrice(const string &prompt, double &value) {
    string line;
    while (readLine(prompt, line)) {
        istringstream in(line);
        char extra;
        if (in >> value && !(in >> extra) && isfinite(value) && value >= 0) return true;
        cout << "Please enter a valid non-negative amount.\n";
    }
    return false;
}

// Text saved to the data files must not be empty and must not contain '|',
// because '|' separates fields in the .txt files.
inline bool readField(const string &prompt, string &value) {
    while (readLine(prompt, value)) {
        if (value.empty() || value.find_first_not_of(" \t") == string::npos) cout << "This field cannot be empty.\n";
        else if (value.find('|') != string::npos) cout << "The '|' character is not allowed.\n";
        else return true;
    }
    return false;
}

// Checks for a real calendar date in YYYY-MM-DD format.
inline bool isValidDate(const string &d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (int i = 0; i < 10; i++)
        if (i != 4 && i != 7 && !isdigit(static_cast<unsigned char>(d[i]))) return false;
    int year = atoi(d.substr(0, 4).c_str());
    int month = atoi(d.substr(5, 2).c_str());
    int day = atoi(d.substr(8, 2).c_str());
    if (year < 1 || month < 1 || month > 12 || day < 1) return false;
    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) daysInMonth[1] = 29;
    return day <= daysInMonth[month - 1];
}

inline bool readDate(const string &prompt, string &value) {
    while (readLine(prompt, value)) {
        if (isValidDate(value)) return true;
        cout << "Please enter a valid date as YYYY-MM-DD (e.g. 2026-12-31).\n";
    }
    return false;
}

// Today's date as YYYY-MM-DD. Dates in this format compare correctly as strings.
inline string todayDate() {
    time_t now = time(nullptr);
    char buffer[11] = "";
    strftime(buffer, sizeof buffer, "%Y-%m-%d", localtime(&now));
    return buffer;
}

#endif
