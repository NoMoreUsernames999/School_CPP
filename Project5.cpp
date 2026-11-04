#include <iostream>
#include <format>
#include <cmath>
#include <string>
#include <iomanip>
#include <random>
using namespace std;


//-----Elsagram-----


string singularCharSort (string input) {

    int stringLength;
    char charStore;

    stringLength = input.length();

    for (int i = 0; i < stringLength; i++) {

        for (int j = i + 1; j < stringLength; j++) {

            //Erase repeating characters.
            if (input[i] == input[j]) {
                input.erase(i, 1);
                j--; //Resync
            }

            stringLength = input.length();

            if (input[i] > input[j]) {

                charStore = input[i];
                input[i] = input[j];
                input[j] = charStore;
            }
        }
    }
    return input;
}

void isElsagram (string firstInput, string secondInput) {

    firstInput = singularCharSort(firstInput);
    secondInput = singularCharSort(secondInput);

        if (firstInput == secondInput) {

            cout << "The two words are an Elsagram!\n";
        } else {

            cout << "The two words are not Elsagrams!\n";
        }
}


//-----The Greatest Palindrome-----


string palindrome (string input) {

    string extractedPalString, palMirror;
    long storedPalindrome, extractedPalindrome;
    int entryLength, palStringLength;
    storedPalindrome = 0, extractedPalindrome = 0;

    entryLength = input.length();

    for (int i = 0; i < entryLength; i++) {

        extractedPalString.clear();
        palMirror.clear();
        extractedPalString += input[i];

        for (int j = i + 1; j < entryLength; j++) {

            extractedPalString += input[j];

            if (input[i] == input[j]) {

                palStringLength = extractedPalString.length() - 1;
                palMirror.clear();

                for (int k = palStringLength; k > -1; k--) {

                    palMirror += extractedPalString[k];
                }

                if (palMirror == extractedPalString) {

                    extractedPalindrome = stoi(extractedPalString,nullptr,10);
                } else {
                    continue;
                }

                if (extractedPalindrome > storedPalindrome) {

                    storedPalindrome = extractedPalindrome;
                }
            }
        }
    }
    return to_string(storedPalindrome);
}


//-----Infinite Rubles-----


string coinString (int numFlips) {

    random_device (random);
    uniform_int_distribution <int> coinChance(1,2);
    int coinState;
    string coinFlipStore = "";

    for (int i = 0; i < numFlips; i++) {

        coinState = coinChance(random);

        if (coinState == 1) {

            coinFlipStore += 'H';
        } else {

            coinFlipStore += 'T';
        }
    }
    return coinFlipStore;
}

string coinSeries (string input) {
    string tempStore = "";
    string permStore = "";
    int stringLength = input.length();

    for (int i = 0; i < stringLength - 1; i++) {

        tempStore.clear();

        for (int k = i; k < stringLength - 1; k++) {

            if (k > i && input[i] != input[k]) {
                break;
            }
            tempStore += input[i];
        }
        if (tempStore.length() > permStore.length()) {

            permStore = tempStore;
        }
    }
    return permStore;
}

double coinFlipAverage (int numberOfCoins, int numberOfFlips) {

    double flipAverage = 0.0;

    for (int i = 0; i < numberOfFlips; i++) {

        flipAverage += coinSeries(coinString(numberOfCoins)).length();
    }
    flipAverage = flipAverage / numberOfFlips;
    return flipAverage;
}

int main() {

    string aString = "2212209190090";

    isElsagram("through", "thorough");
    cout << palindrome(aString) << endl;
    cout << coinFlipAverage(1000,100) << endl;

    return 0;
}