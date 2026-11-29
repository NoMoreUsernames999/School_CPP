#include <iostream>
#include <cmath>
#include <format>
#include <string>
#include <iomanip>
#include <random>
using namespace std;

//-----Problem 1:

void quadratic (double a, double b, double c) {

    double discriminantP1, discriminantP2, discriminantTotal, squareRoot, xOne, xTwo;
    bool complexState = false;

    if (a == 0) {a = 1;}
    if (b == 0) {b = 1;}
    if (c == 0) {c = 1;}

    discriminantP1 = pow(b,2);
    discriminantP2 = 4 * a * c;
    discriminantTotal = discriminantP1 - discriminantP2; //Check if discriminant is negative.

    if (discriminantP2 > discriminantP1) {

        //If discriminant is negative, change the difference to positive
        // before taking root.
        discriminantTotal *= -1;
        complexState = true;
    }

    squareRoot = sqrt(discriminantTotal);
    xOne = (-b + squareRoot) / (2 * a);
    xTwo = (-b - squareRoot) / (2 * a);

    if (complexState == true) {

        //Split values for representing complex form and perform equivalent operation to above.
        squareRoot /= (2 * a);
        xOne = -b / (2 * a);
        cout << format("The solution is:\n{:.3f} + {:.3f}i and {:.3f} - {:.3f}i\n",
            xOne, squareRoot, xOne, squareRoot) << endl;
    } else if (discriminantTotal == 0) {

        cout << format("The solution is:\n {:.3f}\n", xOne) << endl;
    } else {

        cout << format("The solution is:\n{:.3f} and {:.3f}\n", xOne, xTwo) << endl;
    }
}

//Problem 2:

string randomHand (int hand) {

    if (hand == 1) {

        return "rock";
    }
    if (hand == 2) {

        return "paper";
    }
    if (hand == 3) {

        return "scissors";
    }
    return "Null\n";
}

int randomInt () {

    random_device (random);
    uniform_int_distribution <int> aRandomInt(1,3);
    return aRandomInt(random);
}

string usersHandValid (string user) {

    int inputLength;
    inputLength = user.length();

    for (int i = 0; i < inputLength; i++) {
        user[i] = tolower(user[i]);
    }

    do {
        if (user == "rock" || user == "paper" || user == "scissors") {break;}
        cout << "Invalid input, try again\n";
        cin >> user;
    } while (true);

    return user;
}

//rock > scissors > paper

void runRPSGame () {

    string user;
    cout << "Enter rock, paper, or scissors:\n";
    cin >> user;
    string storeUser = usersHandValid(user);
    string storeComputer = randomHand(randomInt());

    if (storeUser == "rock") {

        if (storeComputer == "paper") {

            cout << format("Your hand: {}. Computer's hand: {}",storeUser, storeComputer) << endl;
            cout << "You lose!\n";
        } else if (storeComputer == "scissors") {

            cout << format("Your hand: {}. Computer's hand: {}",storeUser, storeComputer) << endl;
            cout << "You win!\n";
        } else {

            cout << format("Your hand: {}. Computer's hand: {}",storeUser, storeComputer) << endl;
            cout << "It's a draw!\n";
        }
    } else if (storeUser == "paper") {

        if (storeComputer == "scissors") {

            cout << format("Your hand: {}. Computer's hand: {}",storeUser, storeComputer) << endl;
            cout << "You lose!\n";
        } else if (storeComputer == "rock") {

            cout << format("Your hand: {}. Computer's hand: {}",storeUser, storeComputer) << endl;
            cout << "You win!\n";
        } else {

            cout << format("Your hand: {}. Computer's hand: {}",storeUser, storeComputer) << endl;
            cout << "It's a draw!\n";
        }
    } else {

        if (storeComputer == "rock") {

            cout << format("Your hand: {}. Computer's hand: {}",storeUser, storeComputer) << endl;
            cout << "You lose!\n";
        } else if (storeComputer == "paper") {

            cout << format("Your hand: {}. Computer's hand: {}",storeUser, storeComputer) << endl;
            cout << "You win!\n";
        } else {

            cout << format("Your hand: {}. Computer's hand: {}",storeUser, storeComputer) << endl;
            cout << "It's a draw!\n";
        }
    }
}

//-----Problem 3:

int getArea (int length, int width) {

    return length * width;
}

//-----Problem 4:

void hungryCat (int hunger) {

    for (int i = 0; i < hunger; i++) {

        cout << "*meow*" << endl;
    }
}

//-----Problem 5:

void whatDoesTheFoxSay() {

    cout << "A ring-ding-ding...\n";
}

//-----Problem 6:

string coolGuy (string name) {

    cout << format("{}? No, you're cool {}!", name, name) << endl;
    string localString = "cool ";
    return localString += name;
}

//-----Problem 7:

//-----Problem 8:

int averageNumbers() {

    cout << "Enter numbers to calculate the average: \n";
    double sumSeries, userInput, count;
    bool continueAdding = true;

    do {

        cout << "Enter an integer to calculate the average of all entries:\n";
        cin >> userInput;
        sumSeries += userInput;
        count++;
        cout << "Would you like to add another another? Enter 0 for no, or 1 for yes:\n";
        cin >> continueAdding;
    } while (continueAdding == true);

    return sumSeries / count;
}

//-----9:

void badHacking() {

    for (;;) {

        for (int j = 0; j < 10; j++) {

            int random = randomInt();

            if (random == 1) {
                cout << "0";
            } else {
                cout << "1";
            }
        }
        cout << endl;
    }
}

//-----10:

//Pass Value

string lowerCase (string input) {

    string copyInput = input;
    int stringLength = copyInput.length();

    for (int i = 0; i < stringLength; i++) {

        copyInput[i] = tolower(copyInput[i]);
    }
    return copyInput;
}

string upperCase (string input) {

    string copyInput = input;
    int stringLength = copyInput.length();

    for (int i = 0; i < stringLength; i++) {

        copyInput[i] = toupper(copyInput[i]);
    }
    return copyInput;
}

string titleCase (string input) {

    string copyInput = input;
    int stringLength = copyInput.length();
    bool isFirstChar = true;

    for (int i = 0; i < stringLength; i++) {

        if (isFirstChar == true) {

            isFirstChar = false;
            copyInput[i] = toupper(copyInput[i]);

        } else if (isalpha(copyInput[i]) == false) {

            isFirstChar = true;
        }
    }
    return copyInput;
}

//Pass Reference

void lowerCaseConvert (string &input) {

    int stringLength = input.length();

    for (int i = 0; i < stringLength; i++) {

        input[i] = tolower(input[i]);
    }
}

void upperCaseConvert (string &input) {

    int stringLength = input.length();

    for (int i = 0; i < stringLength; i++) {

        input[i] = toupper(input[i]);
    }
}

void titleCaseConvert (string &input) {

    int stringLength = input.length();
    bool isFirstChar = true;

    for (int i = 0; i < stringLength; i++) {

        if (isFirstChar == true) {

            isFirstChar = false;
            input[i] = toupper(input[i]);

        } else if (isalpha(input[i]) == false) {

            isFirstChar = true;
        }
    }
}

int main() {

    return 0;
}