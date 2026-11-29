#include <iostream>
#include <cmath>
#include <string>
#include <format>
#include <iomanip>
#include <random>
#include <cctype>
using namespace std;

int main() {

    //-----Elite Speak-----


    random_device (rd);
    uniform_int_distribution <int> generateRandom(1,2);
    int randomInt, stringLength;
    char charAAlt, charSAlt;
    string userInputLeet;

    cout << "Type something to convert it to Elite Speak: \n";
    getline(cin, userInputLeet);
    stringLength = userInputLeet.length();

    for (int i = 0; i < stringLength; i++) {

        randomInt = generateRandom(rd);

        if (randomInt == 1) {

            charAAlt = '@';
            charSAlt = '$';
        } else {

            charAAlt = '4';
            charSAlt = '5';
        }

        switch (userInputLeet[i]) {
            case 'a':
            case 'A':
                userInputLeet[i] = charAAlt; break;
            case 'b':
            case 'B':
                userInputLeet[i] = '8'; break;
            case 'e':
            case 'E':
                userInputLeet[i] = '3'; break;
            case 'g':
            case 'G':
                userInputLeet[i] = '6'; break;
            case 'l':
            case 'L':
                userInputLeet[i] = '1'; break;
            case 's':
            case 'S':
                userInputLeet[i] = charSAlt; break;
            case 'o':
            case 'O':
                userInputLeet[i] = '0'; break;
            case 't':
            case 'T':
                userInputLeet[i] = '7'; break;
        }
    }

    cout << userInputLeet << endl;


    //-----Arithmetic-----


    int userInput2, operationSelection, numberSize, intStore, operand1, operand2;
    double avgScore, attempts, attemptsCorrect;
    bool continueState = true;
    char operatorChar;
    attempts = 0.0, attemptsCorrect = 0.0, operationSelection = 1, numberSize = 9;

    cout << "Would you like to add, subtract, or multiply?\nEnter the corresponding number:"
        "\n1: Add.\n2: Subtract.\n3: Multiply.\n";
    cin >> userInput2;

    if (userInput2 > 0 && userInput2 < 4) {
        operationSelection = userInput2;
    } else {
        cout << "Invalid input, defaulting to addition.";
    }

    cout << "What digit length numbers would you like to use? Enter a number between 1 and 4.\n";
    cin >> userInput2;

    if (userInput2 > 0 && userInput2 < 5) {

        switch (userInput2) {
            case 1: numberSize = 9; break;
            case 2: numberSize = 99; break;
            case 3: numberSize = 199; break;
            case 4: numberSize = 1999; break;
        }
    } else {
        cout << "Invalid input, defaulting to 1.";
    }

    random_device (random);
    uniform_int_distribution <int> intRange(1,numberSize);

    while (continueState == true) {

        operand1 = intRange(random);
        operand2 = intRange(random);

        if (operationSelection == 1) {

            intStore = operand1 + operand2;
            operatorChar = '+';
        } else if (operationSelection == 2) {

            intStore = operand1 - operand2;
            operatorChar = '-';
        } else {

            intStore = operand1 * operand2;
            operatorChar = '*';
        }

        cout << format("Problem: {} {} {}", operand1, operatorChar, operand2) << endl;
        //add print format shit
        cout << endl;
        cout << "Enter the answer: \n";
        cin >> userInput2;

        if (userInput2 == intStore) {

            cout << "Correct! \n";
            attemptsCorrect++;
        } else {

            cout << "Sorry, that's incorrect! \n";
        }

        attempts++;
        cout << "Would you like to try another? Enter 1 to continue, or 0 to stop here.\n";
        cin >> continueState;
    }

    avgScore = (attemptsCorrect / attempts) * 100;
    cout << "You made " << attempts << " attempts. You answered " << attemptsCorrect << " problems correctly.\n";
    cout << format("Score: {:.2f}%",avgScore) << endl;


    //-----Buddyindrome-----


    unsigned int stringLength3, j;
    bool isAlpha, isDigit;
    string userInput3, userInputStore, reversedString;
    j = 0;

    cout << "Enter a word to check if it's a Buddyindrome: \n";
    cin.ignore();
    getline(cin, userInput3);
    stringLength3 = userInput3.length() - 1;

    for (int i = 0; i <= stringLength3; i++) {
        userInput3[i] = tolower(userInput3[i]);
    }

    for (int i = stringLength3; i >= 0; i--) {

        isAlpha = isalpha(userInput3[i]);
        isDigit = isdigit(userInput3[i]);

        if (isAlpha == true || isDigit == true) {

            reversedString += userInput3[i];
        }

        isAlpha = isalpha(userInput3[j]);
        isDigit = isdigit(userInput3[j]);

        if (isAlpha == true || isDigit == true) {

            userInputStore += userInput3[j];
        }

        j++;
    }

    if (userInputStore == reversedString) {

        cout << "It is a Buddyindrome!\n";
    } else {

        cout << "It is not a Buddyindrome :(\n";
    }

    return 0;
}