#include <iostream>
#include <cmath>
#include <format>
#include <random>
#include <string>
using namespace std;


/*
*Write a a function that, ultimately, plays 3 rounds of this game. We should
print out ascii art of the die rolls. Each round should ask the user the three questions and
give them one point for each correct answer. After playing the rounds, we should print out
the score.

Then you roll a dice and answer how many polar bears there are, how many fish
there are, and if the polar bears catch any fish.
 */

string asciiDice (int diceValue) {

    string storeReturn;

    switch (diceValue) {

        case 1: storeReturn =
            "-------\n"
            "|     |"
            "|  *  |\n"
            "|     |\n"
            "-------\n";
            break;
        case 2: storeReturn =
            "-------\n"
            "|*    |\n"
            "|     |\n"
            "|    *|\n"
            "-------\n";
            break;
        case 3: storeReturn =
            "-------\n"
            "|*    |\n"
            "|  *  |\n"
            "|    *|\n"
            "-------\n";
            break;
        case 4: storeReturn =
            "-------\n"
            "|*   *|\n"
            "|     |\n"
            "|*   *|\n"
            "-------\n";
            break;
        case 5: storeReturn =
            "-------\n"
            "|*   *|\n"
            "|  *  |\n"
            "|*   *|\n"
            "-------\n";
            break;
        case 6: storeReturn =
            "-------\n"
            "|*   *|\n"
            "|*   *|\n"
            "|*   *|\n"
            "-------\n";
        default: storeReturn = "Error: Dice generation failed.\n";
    }
    return storeReturn;
}

int diceRoll () {

    random_device (random);
    uniform_int_distribution <int> dice(1,6);
    int storeDice = dice(random);
    return storeDice;
}

int playPolarBears (int diceInput) {

    int userInputNumBear, userInputNumFish, diceOutcome, pointsBear, pointsFish, pointsCatch;
    diceOutcome = diceRoll(), pointsBear = 0, pointsFish = 0, pointsCatch = 0;
    string userInputYN;

    cout << asciiDice(diceOutcome) << endl;
    cout << "How many bears are there?\n";
    cin >> userInputNumBear;
    cout << "How many fish are there?\n";
    cin >> userInputNumFish;
    cout << "Do the bears catch any fish?\n";
    cin >> userInputYN;

    if (diceOutcome % 2 == 0) {

        if (userInputNumBear == diceOutcome) {pointsBear++;}
        if (userInputNumFish % 2 == 1 && userInputNumFish < 6 && userInputNumFish > 0) {
            if (true) {}
        }

    } else {


    }
}

int main() {



    return 0;
}