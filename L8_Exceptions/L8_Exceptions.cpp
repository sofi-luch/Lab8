/****************************************
* ФИ: Лучникова София                   *
* Название: Исключения                  *
* Вариант: 13                           *
****************************************/

#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>

using namespace std;

int parseInteger(const string& text) {
  size_t used = 0;
  int value = 0;
  try {
    value = stoi(text, &used);
  }

  catch (const exception&) {
    throw invalid_argument("The string is not an integer");
  }

  if (used != text.size()) {
    throw invalid_argument("There are extra symbols after the number");
  }
  return value;
}

double averageSpeed(int distanceKilometers, int timeHours) {

  if (distanceKilometers < 1 || distanceKilometers > 10000) {
    throw out_of_range("The distance should be from 1 to 10,000 km");
  }

  if (timeHours < 1 || timeHours > 10000) {
    throw out_of_range("The time should be between 1 and 10,000 hours");
  }

  return static_cast<double>(distanceKilometers) / timeHours;
}

int main() {
  try {
    string distance;
    string hours;
  
    if (cout << "distance = ", !getline(cin, distance) || cout << "hours = ", !getline(cin, hours)) {
       throw runtime_error("Need two lines of source data");
    }

    int distanceKilometers = parseInteger(distance);
    int timeHours = parseInteger(hours);

    double speed = averageSpeed(distanceKilometers, timeHours);

    cout << fixed << setprecision(2);
    cout << "Average speed: " << speed << " km/h\n";

    if (speed > 90.0) {
      cout << "Warning: speed exceeds 90 km/h\n";
    }
  }

  catch (const invalid_argument& error) {
    cerr << "Incorrect number format: "
         << error.what() << '\n';
    return 1;
  }

  catch (const out_of_range& error) {
    cerr << "Invalid value: "
         << error.what() << '\n';
    return 1;
  }

  catch (const exception& error) {
    cerr << "The operation could not be completed: "
         << error.what() << '\n';
    return 1;
  }

  return 0;
}
