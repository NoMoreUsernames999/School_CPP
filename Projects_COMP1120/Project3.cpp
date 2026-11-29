#include <iostream>
#include <random>
#include <cmath>
#include <format>
#include <string>
using namespace std;

int main() {

    //---Alphabet Quizes-----


    random_device (random);
    uniform_int_distribution <int> randomDist1(1,3);
    int quizSelection = randomDist1(random);
    int alphabetCheck;
    char alphabetInput;
    string alphabetStore;

    if (quizSelection == 1) {

        //INPUT VALIDATION;
        // Check range, convert check to lower case equivalent.
        //or set the check variable based on the range of the input?

        cout << "Enter the alphabet in order one letter at a time.\n";
        alphabetCheck = 97; //Begin at ASCII 'a'.

        //ASCII range of 'a-z'.
        for (; alphabetCheck < 123; alphabetCheck++) {

            cin >> alphabetInput;
            //cout << "DEBUG INPUT: " << alphabetInput << endl;

            //Input validation to shift compared value by the constant diff
            // of upper case to lower case.
            if (alphabetInput < 91 && alphabetInput > 64) {

                alphabetInput += 32;
            }

            if (alphabetInput == alphabetCheck) {

                //alphabetStore += alphabetInput;
                //cout << "DEBUG STORE: " << alphabetStore << endl;
                //cout << "DEBUG CHECK: " << alphabetCheck << endl;
            } else {

                cout << "You did not enter the correct letter! Exiting quiz.\n";
                break;
            }
        }

    } else if (quizSelection == 2) {

        cout << "Enter the alphabet backwards one letter at a time.\n";
        alphabetCheck = 122; //Begin at ASCII 'z'.

        //ASCII range of 'z-a'.
        for (; alphabetCheck > 96; alphabetCheck--) {

            cin >> alphabetInput;
            //cout << "DEBUG INPUT: " << alphabetInput << endl;

            //Input validation.
            if (alphabetInput < 91 && alphabetInput > 64) {

                alphabetInput += 32;
            }

            if (alphabetInput == alphabetCheck) {

                //alphabetStore += alphabetInput;
                //cout << "DEBUG STORE: " << alphabetStore << endl;
                //cout << "DEBUG CHECK: " << alphabetCheck << endl;
            } else {

                cout << "You did not enter the correct letter! Exiting quiz.\n";
                break;
            }
        }

    } else if (quizSelection == 3) {

        cout << "Enter every OTHER letter of the alphabet one letter at a time.\n";
        alphabetCheck = 97; //Begin at ASCII 'a'.

        //ASCII range 'a-z', skip 2 digits for every other char.
        for (; alphabetCheck < 122; alphabetCheck += 2) {

            cin >> alphabetInput;
            //cout << "DEBUG INPUT: " << alphabetInput << endl;

            //Input validation.
            if (alphabetInput < 91 && alphabetInput > 64) {

                alphabetInput += 32;
            }

            if (alphabetInput == alphabetCheck) {

                //alphabetStore += alphabetInput;
                //cout << "DEBUG STORE: " << alphabetStore << endl;
                //cout << "DEBUG CHECK: " << alphabetCheck << endl;
            } else {

                cout << "You did not enter the correct letter! Exiting quiz.\n";
                break;
            }
        }

    } else {

        cout << "An error occurred with the random generation.\n";
    }


    //----dorsW-----


    int stringLength, validationOffset1, validationOffset2;
    char charStore;
    string userInput2, sortedString;

    cout << "Enter a word: \n";
    cin >> userInput2;
    stringLength = userInput2.length();

    for (int i = 0; i < stringLength; i++)
    {
        //+1 to avoid checking a value against itself.
        for (int j = i + 1; j < stringLength; j++)
        {
            //Input validation for upper case letters.
            if (userInput2[i] < 91 && userInput2[i] > 64) {

                validationOffset1 = 32;
            } else {

                validationOffset1 = 0;
            }
            if (userInput2[j] < 91 && userInput2[i] > 64) {

                validationOffset2 = 32;
            } else {

                validationOffset2 = 0;
            }

            if (userInput2[i] + validationOffset1 > userInput2[j] + validationOffset2)
            {
                //REMINDER: IS A BASIC SWAPPING ALGORITHM.
                //Can park values in a temp variable! No need for
                // triple loops! Var rotation.
                charStore = userInput2[i];
                userInput2[i] = userInput2[j];
                userInput2[j] = charStore;
            }
        }
    }

    cout << userInput2 << endl;


    //-----Probably?-----

    //mod 10, then divide input by 10 to get rid of zeros, then repeat. Alternate slicing off stored number and slicing
    // off zeros. Iterate though each digit until input is 0.
    //as soon as a 7 is encountered, break to next iteration. Only care about each unique number having at least one 7.

    int moddedStore = 1;
    double numberOf7, digitLength, probability;
    numberOf7 = 0.0, digitLength = 1.0;
    long userInput3, userInput3A, inputSlicer, mult10Slicer;

    cout << "Enter a number for n < 10 to calculate the probability that an n digit number has a 7 in it: \n";
    cin >> userInput3A;
    userInput3 = pow(10,userInput3A) - 1;

    inputSlicer = userInput3;

    while (inputSlicer > 0) {

        inputSlicer /= 10;
        digitLength *= 10;
    }

    while (userInput3 > 0) {

        cout << "DEBUG COUNT: " << numberOf7 << endl;
        cout << "DEBUG INPUT: " << userInput3 << endl;

        inputSlicer = userInput3;

        while (moddedStore > 0) {

            moddedStore = inputSlicer % 10;
            mult10Slicer = inputSlicer;

            //Account for multiples of 10.
            //if mod 10 == 0, loop dividing by 10 until it doesn't.
            while (moddedStore == 0) {

                if (inputSlicer % 10 < 10) {

                    moddedStore = mult10Slicer / 10;
                }
                mult10Slicer /= 10;
            }

            if (moddedStore == 7) {

                numberOf7++;
                break;
            }

            inputSlicer /= 10;
            //Fix
            if (inputSlicer == 0) {
                break;
            }
        }

        userInput3--;
    }

    probability = (numberOf7 / digitLength) * 100;
    cout << format("The probability is: {:.2f}%",probability) << endl;

    /*
    cout << "Enter a number for n < 10 to calculate the probability that an n digit number has a 7 in it: \n";
    cin >> userInput3;

    probability = (1 - (pow(9,userInput3) / pow(10, userInput3))) * 100;
    cout << format("The probability is: {:.2f}%",probability) << endl;
    */

    return 0;
}