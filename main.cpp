#include <iostream>
#include <iomanip>
using namespace std;

const int DAYS = 7;
const double DAILY_TARGET = 2.0;
const double WEEKLY_TARGET = 10.0;
const int REQUIRED_TARGET_DAYS = 4;
const int REQUIRED_STREAK = 3;

struct WeeklyStats { // Structure to hold weekly statistics
double totalHours; // Total study hours for the week
int targetDays; // Number of days meeting the daily target
int longestStreak; // Longest consecutive days meeting the target
};

void readStudyHours(double hours[]) { // Function to read study hours for each day of the week

  cout << "Enter study hours for each day this week.\n";
  for (int day = 0; day < DAYS; day++) { // Loop through each day of the week
    cout << "Day " << day + 1 << ": ";
    cin >> hours[day];
    while (hours[day] < 0) {
      cout << "Hours cannot be negative. Try again: ";
      cin >> hours[day];
    }
  }
}

WeeklyStats analyzeWeek(const double hours[]) { // Function to analyze the week's study hours and return statistics

  WeeklyStats stats = {0, 0, 0}; // Initialize statistics to zero
  int currentStreak = 0; // Variable to track the current streak of days meeting the target

  for (int day = 0; day < DAYS; day++) { // Loop through each day of the week
    stats.totalHours += hours[day]; // Accumulate total study hours
    if (hours[day] >= DAILY_TARGET) { // Check if the daily target is met
      stats.targetDays++; // Increment the count of days meeting the target
      currentStreak++; // Increment the current streak of days meeting the target
    if (currentStreak > stats.longestStreak) // Update the longest streak if the current streak exceeds it
      stats.longestStreak = currentStreak; // Update longest streak
    } else { // If the daily target is not met, reset the current streak
        currentStreak = 0;
    }
  }
return stats;
}

void printReport(const WeeklyStats& stats) {
  bool metAllGoals = stats.totalHours >= WEEKLY_TARGET && // Check if all goals are met
  stats.targetDays >= REQUIRED_TARGET_DAYS && //Check if the number of days meeting the target is sufficient
  stats.longestStreak >= REQUIRED_STREAK; //Check if the longest streak meets the requirement
  cout << fixed << setprecision(1);
  cout << "\nTotal hours: " << stats.totalHours << '\n';
  cout << "Days at or above " << DAILY_TARGET << " hours: "
  << stats.targetDays << '\n';
  cout << "Longest streak: " << stats.longestStreak << " days\n";
  cout << (metAllGoals ? "You met all study goals.\n"
  : "You did not meet all study goals.\n");
}

int main() { // Main function to run the study goal tracker
  double studyHours[DAYS]; // Array to hold study hours for each day
  cout << "Welcome to our Study Goal Tracker!\n";
  cout << "Goals: 10 total hours, 4 days over two hours, and a 3-day"
  "streak.\n";
  readStudyHours(studyHours); // Read study hours from user input
  WeeklyStats stats = analyzeWeek(studyHours); // Analyze the week's study hours
  printReport(stats); // Print the report based on the analysis
  return 0;

}