#include <format>
#include <iostream>
using namespace std;


int area (int length, int width) {

    return length * width;
}

int perimeter (int length, int width) {

    return (length * 2) + (width * 2);
}

string isSquare (int length, int width) {

    if (length == width) {

        return "Yes";
    }
    return "No";
}

double fuelNeeded (double distance, double mpg) {

    return distance / mpg;
}

double tripCost (double fuelNeeded, double fuelPrice) {

    return fuelNeeded * fuelPrice;
}

void calculateTrip (double distance, double mpg, double price) {

    double fuelNeededLocal = fuelNeeded(distance,mpg);
    double costOfTrip = tripCost(fuelNeededLocal, price);

    //Fuel needed in gallons.
    cout << format("For this trip you will need {:.2f} gallons.",fuelNeededLocal) << endl;
    //Trip cost in dollars.
    cout << format("This trip will cost you ${:.2f}",costOfTrip) << endl;
}

//Write a program that asks the user to enter the number of employees. For each employee,
//call a function that prompts the user to enter the hours worked during the week and the
//hourly pay rate. The function should then call another function to calculate the weekly
//earnings. Finally, display the net weekly earnings for each employee from the main
//function.

double weeklyRate (double hours, double wage) {

    return hours * wage;
}

double employeeEarnings () {

    double hoursWorked, hourlyRate;

    cout << "Enter the employee's hours worked: \n";
    cin >> hoursWorked;
    cout << "Enter the employee's hourly rate: \n";
    cin >> hourlyRate;

    return weeklyRate(hoursWorked, hourlyRate);
}


int main() {

    //-----Problem 1:


    int length, width;

    cout << "Enter the length of a rectangle: \n";
    cin >> length;
    cout << "Enter the width of a rectangle: \n";
    cin >> width;

    cout << "The area is: " << area(length,width) << endl;
    cout << "The perimeter is: " << perimeter(length,width) << endl;
    cout << "Is the rectangle a square: " << isSquare(length,width) << endl;



    //-----Problem 2:


    double inputDistance, inputMpg, inputGasPrice;

    cout << "Enter the distance you will travel for this trip: \n";
    cin >> inputDistance;
    cout << "Enter the fuel efficiency of your car in miles per gallon: \n";
    cin >> inputMpg;
    cout << "Enter the cost for one gallon of gas: \n";
    cin >> inputGasPrice;

    calculateTrip(inputDistance, inputMpg, inputGasPrice);


    //-----Problem 3:


    int employeeCount;
    double sumNetEarning = 0.0;

    cout << "Enter the number of employees you have: \n";
    cin >> employeeCount;

    for (int i = 0; i < employeeCount; i++) {

        cout << format("For employee number {}:", i + 1) << endl;
        sumNetEarning = employeeEarnings();
        cout << format("This week's net earnings for this employee: {:.2f}",sumNetEarning) << endl;
    }

    return 0;
}