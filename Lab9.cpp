#include <iostream>
#include <cmath>
#include <format>
#include <iomanip>
#include <string>
using namespace std;


int main() {

    //-----Problem 1:


    int userInput1;

    cout << "Enter a number to check if it is prime: \n";
    cin >> userInput1;

    if (userInput1 > 2) {

        for (int i = 2; i < userInput1; i += 2) {

            if (userInput1 % i == 0) {

                cout << "The number is not prime.\n";
                break;
            }

            if (i == userInput1 - 1) {

                cout << "The number is prime.\n";
            }
        }
    } else {

        cout << "The number is prime.\n";
    }


    //-----Problem 2:


    int userInput2, denomDiff2;
    double sumSeries2, iFloat2;
    iFloat2 = 1.0, sumSeries2 = 0.0, denomDiff2 = 0;

    cout << "Enter an integer to calculate the sum series: \n";
    cin >> userInput2;

    for (; iFloat2 <= userInput2; iFloat2++) {

        sumSeries2 += iFloat2 / (userInput2 - denomDiff2);
        denomDiff2++;
    }

    cout << "Sum total: " << fixed << setprecision(2) << sumSeries2 << endl;


    //-----Problem 3:


    int userInput3, denomDiff3;
    double sumSeries3, iFloat3;
    denomDiff3 = 0, sumSeries3 = 0.0, iFloat3 = 1.0;

    cout << "Enter an integer to calculate the sum series: \n";
    cin >> userInput3;

    for (; denomDiff3 < userInput3; denomDiff3++) {

        sumSeries3 += iFloat3 / (userInput3 - denomDiff3);
        iFloat3++;
    }

    cout << "Sum total: " << fixed << setprecision(2) << sumSeries3 << endl;


    //-----Problem 4:

    
    int courseCount, courseScore, scoreSum;
    double scoreAverage;

    cout << "How many courses do you have?\n";
    cin >> courseCount;

    for (int i = 0; i < courseCount; i++) {

        cout << "Enter your score for course " << i + 1 << endl;
        cin >> courseScore;
        scoreSum += courseScore;
    }

    scoreAverage = scoreSum / courseCount;
    cout << "Your average score is: " << fixed << setprecision(2) << scoreAverage << endl;

    return 0;
}