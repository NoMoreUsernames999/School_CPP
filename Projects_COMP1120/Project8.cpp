#include <format>
#include <iostream>
#include <random>
#include <windows.h>
using namespace std;


//=====Utilities=====

int dynRandom (int min, int max) {

    random_device(random);
    uniform_int_distribution <int> generate(min,max);
    int randomInt = generate(random);
    return randomInt;
}

const int _col_span = 24;
const int _row_span = 32;

//===================


//-----Problem 1: Matrix Fill-----


void setMatrixCell (int inputArray[_row_span][_col_span]) {

    for (int i = 0; i < _col_span; i++) {
        for (int j = 0; j < _row_span; j++) {
            inputArray[j][i] = dynRandom(10,99);
        }
    }
}


//-----Problem 1: Matrix Print-----


void printMatrix (int inputArray[_row_span][_col_span]) {

    for (int i = 0; i < _col_span; i++) {
        for (int j = 0; j < _row_span; j++) {
             cout << inputArray[j][i] << ", ";
        }
        cout << endl;
    }
}


//-----Problem 2: A Great Fire-----


const int _dirt = 0;
const int _grass = 1;
const int _tree = 2;
const int _fire = 3;
const int _fire2 = 4; //Fire under guard value to avoid cascade.


//=====Utilities=====

//Pass min max (1, n) with n > 1 desired forest density. 7 = 100% density.
void generateForest (int forestCells[_row_span][_col_span], int maxDensity) {

    int cell;
    //Forest cell guard.
    if (maxDensity < 7) {
        maxDensity = 7;
    }

    for (int i = 0; i < _col_span; i++) {
        for (int j = 0; j < _row_span; j++) {

            cell = dynRandom(1,maxDensity);
            switch (cell) {
                case 1: case 2: case 3: case 4:
                    cell = _tree;
                    break;
                case 5: case 6: case 7:
                    cell = _grass;
                    break;
                default:
                    cell = _dirt;
            }
            forestCells[j][i] = cell;
        }
    }
}

void forestPrinter (int forestCells[_row_span][_col_span]) {

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    int getChar;
    cout << format("+{:-^{}}+", "", _row_span * 3) << endl;

    for (int i = 0; i < _col_span; i++) {
        cout << "|";
        for (int j = 0; j < _row_span; j++) {

            getChar = forestCells[j][i];
            switch (getChar) {
                case 1:
                    SetConsoleTextAttribute(hConsole, 3);
                    cout << " " << 'G' << " "; break;
                case 2:
                    SetConsoleTextAttribute(hConsole, 3);
                    cout << " " << 'T' << " "; break;
                case 3: case 4:
                    SetConsoleTextAttribute(hConsole, 4);
                    cout << " " << 'F' << " "; break;
                default:
                    SetConsoleTextAttribute(hConsole, 0);
                    cout << " " << ' ' << " "; break;
            }
            SetConsoleTextAttribute(hConsole, 15);
        }
        cout << "|" << endl;
    }
    cout << format("+{:-^{}}+", "", _row_span * 3) << endl;
}

bool isCellValid (int forestCells[_row_span][_col_span], int cellX, int cellY, int cardinal) {

    //Check the cardinal directions for a valid cell to spread fire to (within bounds & not on fire or dirt).
    //Check bounds first to avoid index out of bounds.

    if (cardinal == 1 && cellY > 0 && forestCells[cellX][cellY - 1] != _fire && forestCells[cellX][cellY - 1] != _dirt) {
        return true;
    }
    if (cardinal == 3 && cellY < _col_span - 1 && forestCells[cellX][cellY + 1] != _fire && forestCells[cellX][cellY + 1] != _dirt) {
        return true;
    }
    if (cardinal == 2 && cellX < _row_span - 1 && forestCells[cellX + 1][cellY] != _fire && forestCells[cellX + 1][cellY] != _dirt) {
        return true;
    }
    if (cardinal == 4 && cellX > 0 && forestCells[cellX - 1][cellY] != _fire && forestCells[cellX - 1][cellY] != _dirt) {
        return true;
    }
    return false;
}

//Element = global const cell type.
void setCell (int forestCells[_row_span][_col_span], int cellX, int cellY, int cardinal, int element) {

    switch (cardinal) {
        case 1: forestCells[cellX][cellY - 1] = element; break;
        case 3: forestCells[cellX][cellY + 1] = element + 1; break; //Guard value to prevent cascading fire generation,
        case 2: forestCells[cellX + 1][cellY] = element + 1; break; // decremented within the same pass back to 3.
        case 4: forestCells[cellX - 1][cellY] = element;
    }
}

//Pass dynRandom as chance.
void startFires (int forestCells[_row_span][_col_span], int chance) {

    int random;

    for (int i = 0; i < _col_span; i++) {
        for (int j = 0; j < _row_span; j++) {

            random = dynRandom(1,chance);
            if (random == 1 && forestCells[j][i] != _dirt) {
                forestCells[j][i] = _fire;
            }
        }
    }
}

//=========================

//-----Burn The Forest-----

void burnTheForest (int forestCells[_row_span][_col_span], int fireChance, int forestDensity) {

    int userInput;
    bool noFire;

    generateForest(forestCells, forestDensity);
    forestPrinter(forestCells);
    cout << "Input 1 to start the fire. Continue inputting 1 to spread the fire. \n"
        "Input 2 to exit: \n";
    cin >> userInput;

    //Chance 1/n, n = max.
    startFires(forestCells, fireChance);
    forestPrinter(forestCells);
    cin >> userInput;

    do {
        noFire = true; //Set default exit state if no fire found.

        for (int i = 0; i < _col_span; i++) {
            for (int j = 0; j < _row_span; j++) {
                //Iterate until fire cell is found.
                if (forestCells[j][i] == _fire || forestCells[j][i] == _fire2) {
                    //Make note fire was found.
                    noFire = false;
                    //If cell is a fire cell already generated this round, skip it and remove its guard value.
                    if (forestCells[j][i] == 4) {
                        forestCells[j][i] -= 1;
                        continue;
                    }
                    int k = 1;
                    //Update fire cells.
                    while (k < 5) {
                        if (isCellValid(forestCells, j, i, k) == true) {
                            setCell(forestCells, j, i, k, _fire);
                        }
                        k++;
                    }
                    forestCells[j][i] = _dirt; //Clear current burnt out cell to dirt.
                }
            }
        }
        forestPrinter(forestCells);
        cin >> userInput;
        if (noFire == true) {
            cout << "The fire has burned out!\n";
            break;
        }
    } while (userInput != 2);
}


int main() {

    int testForest[_row_span][_col_span] = {};
    burnTheForest(testForest,8,12);

    return 0;
}