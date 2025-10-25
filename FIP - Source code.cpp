#include <iostream>
#include <string> // For string input
#include <cmath>  // For rounding and any math operations
using namespace std;

// Constants for conversions and analysis
const int DAYS_IN_MONTH = 30;
const float MIN_NIGHT_TEMP = 55.0;
const float MAX_NIGHT_TEMP = 62.0;
const float MIN_DAY_TEMP = 70.0;
const float MAX_DAY_TEMP = 80.0;

// Function declarations
void inputTemperature(float dayTemps[], float nightTemps[], int& recordedDays);
void displayTemperatures(const float dayTemps[], const float nightTemps[], int recordedDays);
float calculateDailyFluctuation(float dayTemp, float nightTemp);
void calculateMonthlyFluctuation(const float dayTemps[], const float nightTemps[], int recordedDays, float& avgFluctuation);
void analyzeSuitability(const float dayTemps[], const float nightTemps[], int recordedDays);
float convertToFahrenheit(float celsius);
float convertToCelsius(float fahrenheit);
void findAveragesAndExtremes(const float dayTemps[], const float nightTemps[], int recordedDays);
void displayDailyFluctuations(const float dayTemps[], const float nightTemps[], int recordedDays);
void modifyTemperature(float dayTemps[], float nightTemps[], int recordedDays);

// Function to round numbers to 2 decimal places
float roundToTwoDecimals(float value) 
{
    return round(value * 100) / 100;
}

// Function to get a valid numerical input
float getValidTemperature(const string& prompt) 
{
    float temp;
    while (true) 
	{
        cout << prompt;
        if (cin >> temp) {
            cin.ignore(10000, '\n'); // Clear input buffer
            return temp;
        } else {
            cout << "Invalid input. Please enter a valid number.\n";
            cin.clear(); // Clear error flag
            cin.ignore(10000, '\n'); // Discard invalid input
        }
    }
}

// Function to get a valid menu choice
int getValidChoice() {
    int choice;
    while (true) {
        cout << "Enter your choice: ";
        if (cin >> choice && choice >= 1 && choice <= 7) 
		{
            cin.ignore(10000, '\n'); // Clear input buffer
            return choice;
        } else {
            cout << "Invalid choice. Please enter a number carefully.\n";
            cin.clear(); // Clear error flag
            cin.ignore(10000, '\n'); // Discard invalid input
        }
    }
}

int main() {
    float dayTemps[DAYS_IN_MONTH] = {0}, nightTemps[DAYS_IN_MONTH] = {0};
    int choice;
    int recordedDays = 0;

    do {
        cout << "\n< Orchi Flora - Temperature Analyzing System Menu >\n\n";
        cout << "1- Input temperatures for the month\n";
        cout << "2- Display daily temperatures and monthly summary\n";
        cout << "3- Calculate and display daily and monthly temperature fluctuation\n";
        cout << "4- Analyze suitability for orchid growth\n";
        cout << "5- Convert temperature\n";
        cout << "6- Modify recorded temperatures\n";
        cout << "7- Exit\n\n";
        
        choice = getValidChoice();

        switch (choice) {
        case 1:
            inputTemperature(dayTemps, nightTemps, recordedDays);
            break;
        case 2:
            displayTemperatures(dayTemps, nightTemps, recordedDays);
            break;
        case 3:
            displayDailyFluctuations(dayTemps, nightTemps, recordedDays);
            break;
        case 4:
            analyzeSuitability(dayTemps, nightTemps, recordedDays);
            break;
        case 5: {
            int conversionType;
            cout << "Select conversion type:\n";
            cout << "1. Celsius to Fahrenheit\n";
            cout << "2. Fahrenheit to Celsius\n";
            conversionType = getValidChoice();

            float temp;
            if (conversionType == 1) {
                temp = getValidTemperature("Enter temperature in Celsius: ");
                cout << "Temperature in Fahrenheit: " << convertToFahrenheit(temp) << "°F\n";
            } else if (conversionType == 2) {
                temp = getValidTemperature("Enter temperature in Fahrenheit: ");
                cout << "Temperature in Celsius: " << convertToCelsius(temp) << "°C\n";
            } else {
                cout << "Invalid choice! Please enter 1 or 2.\n";
            }
            break;
        }
        case 6:
            modifyTemperature(dayTemps, nightTemps, recordedDays);
            break;
        case 7:
            cout << "Exiting program...\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 7);

    return 0;
}

// Function to input temperatures for a specific day in Fahrenheit
void inputTemperature(float dayTemps[], float nightTemps[], int& recordedDays) 
{
    int day;
    char continueInput;

    do {
        if (recordedDays >= DAYS_IN_MONTH) {
            cout << "Temperature data for the month is already recorded.\n";
            return;
        }

        cout << "Enter the day number (1 to " << DAYS_IN_MONTH << ") for which you want to input temperatures: ";
        day = getValidChoice(); // Get day number from user


        if (dayTemps[day - 1] != 0 || nightTemps[day - 1] != 0) 
		{
            cout << "Temperatures for Day " << day << " are already recorded.\n";
            continue;
        }

        cout << "Day " << day << " - Enter daytime temperature (°F): ";
        float tempF = getValidTemperature(""); // Input in Fahrenheit
        cout << "Day " << day << " - Enter nighttime temperature (°F): ";
        float nightTempF = getValidTemperature(""); // Input in Fahrenheit

        dayTemps[day - 1] = tempF; // Store temperature for the specified day
        nightTemps[day - 1] = nightTempF;

        if (day > recordedDays) 
		{
            recordedDays = day; // Update recordedDays if necessary
        }

        cout << "Temperature recorded for Day " << day << ".\n";

        if (recordedDays < DAYS_IN_MONTH) 
		{
            cout << "\nDo you want to continue to enter temperatures for another day? (Y/N): ";
            cin >> continueInput;
        } else {
            continueInput = 'N';
        }


    } while (continueInput == 'Y' || continueInput == 'y');

    cout << "Returning to menu...\n";
}

// Function to display temperatures for recorded days
void displayTemperatures(const float dayTemps[], const float nightTemps[], int recordedDays) 
{
    if (recordedDays == 0) 
	{
        cout << "No temperature data available.\n";
        return;
    }

    cout << "\n--- Recorded Daily Temperatures ---\n";
    for (int i = 0; i < recordedDays; i++) 
	{
        cout << "Day " << (i + 1) << " - Day: " << dayTemps[i] << "°F, Night: " << nightTemps[i] << "°F\n";
    }

    findAveragesAndExtremes(dayTemps, nightTemps, recordedDays);
}

// Function to display daily temperature fluctuations
void displayDailyFluctuations(const float dayTemps[], const float nightTemps[], int recordedDays) 
{
    if (recordedDays == 0) 
	{
        cout << "No temperature data available.\n";
        return;
    }

    float totalFluctuation = 0.0;

    cout << "\n--- Daily Temperature Fluctuations ---\n";
    for (int i = 0; i < recordedDays; i++) 
	{
        float dailyFluctuation = calculateDailyFluctuation(dayTemps[i], nightTemps[i]);
        cout << "Day " << (i + 1) << " - Fluctuation: " << roundToTwoDecimals(dailyFluctuation) << "°F\n";
        totalFluctuation += dailyFluctuation;
    }

    float avgFluctuation = totalFluctuation / recordedDays;
    cout << "Average temperature fluctuation for the month: " << roundToTwoDecimals(avgFluctuation) << "°F\n";
}

// Function to calculate daily temperature fluctuation
float calculateDailyFluctuation(float dayTemp, float nightTemp) 
{
    return dayTemp - nightTemp;
}

// Function to calculate monthly average temperature fluctuation
void calculateMonthlyFluctuation(const float dayTemps[], const float nightTemps[], int recordedDays, float& avgFluctuation) 
{
    float totalFluctuation = 0.0;
    for (int i = 0; i < recordedDays; i++) 
	{
        totalFluctuation += calculateDailyFluctuation(dayTemps[i], nightTemps[i]);
    }
    avgFluctuation = totalFluctuation / recordedDays;
}

// Function to analyze temperature suitability
void analyzeSuitability(const float dayTemps[], const float nightTemps[], int recordedDays) 
{
    int suitableDays = 0;

    for (int i = 0; i < recordedDays; i++) {
        if (dayTemps[i] >= MIN_DAY_TEMP && dayTemps[i] <= MAX_DAY_TEMP && 
            nightTemps[i] >= MIN_NIGHT_TEMP && nightTemps[i] <= MAX_NIGHT_TEMP) 
			{
            suitableDays++;
        }
    }

    cout << "Number of suitable days for orchid growth: " << suitableDays << " out of " << recordedDays << " days\n";
}

// Function to convert Celsius to Fahrenheit
float convertToFahrenheit(float celsius)
 {
    return (celsius * 9.0 / 5.0) + 32.0;
}

// Function to convert Fahrenheit to Celsius
float convertToCelsius(float fahrenheit) 
{
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

// Function to find and display average, max, and min temperatures for the month
void findAveragesAndExtremes(const float dayTemps[], const float nightTemps[], int recordedDays) 
{
    if (recordedDays == 0) 
	{
        cout << "No temperature data available.\n";
        return;
    }

    float totalDayTemp = 0.0, totalNightTemp = 0.0;
    float maxDayTemp = dayTemps[0], minDayTemp = dayTemps[0];
    float maxNightTemp = nightTemps[0], minNightTemp = nightTemps[0];

    for (int i = 0; i < recordedDays; i++) 
	{
        totalDayTemp += dayTemps[i];
        totalNightTemp += nightTemps[i];

        if (dayTemps[i] > maxDayTemp) maxDayTemp = dayTemps[i];
        if (dayTemps[i] < minDayTemp) minDayTemp = dayTemps[i];

        if (nightTemps[i] > maxNightTemp) maxNightTemp = nightTemps[i];
        if (nightTemps[i] < minNightTemp) minNightTemp = nightTemps[i];
    }

    float avgDayTemp = totalDayTemp / recordedDays;
    float avgNightTemp = totalNightTemp / recordedDays;

    cout << "\n--- Monthly Summary ---\n";
    cout << "Average daytime temperature: " << roundToTwoDecimals(avgDayTemp) << "°F\n";
    cout << "Average nighttime temperature: " << roundToTwoDecimals(avgNightTemp) << "°F\n";
    cout << "Maximum daytime temperature: " << maxDayTemp << "°F\n";
    cout << "Minimum daytime temperature: " << minDayTemp << "°F\n";
    cout << "Maximum nighttime temperature: " << maxNightTemp << "°F\n";
    cout << "Minimum nighttime temperature: " << minNightTemp << "°F\n";
}

// Function to modify temperatures
void modifyTemperature(float dayTemps[], float nightTemps[], int recordedDays) 
{
    if (recordedDays == 0) 
	{
        cout << "No temperature data available to modify.\n";
        return;
    }

    int day;
    cout << "Enter the day number to modify (1-" << recordedDays << "): ";
    cin >> day;

    // Validate day input
    if (day < 1 || day > recordedDays) 
	{
        cout << "Invalid day number.\n";
        return;
    }

    // Adjust day index for 0-based array
    int index = day - 1;

    // Input new temperatures
    cout << "Enter new daytime temperature for Day " << day << " (°F): ";
    dayTemps[index] = getValidTemperature("");
    cout << "Enter new nighttime temperature for Day " << day << " (°F): ";
    nightTemps[index] = getValidTemperature("");

    cout << "Temperature updated successfully.\n";
}