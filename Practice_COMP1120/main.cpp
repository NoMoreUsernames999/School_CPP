#include <format>
#include <iostream>
#include <random>
using namespace std;

//-----Problem 1:

void arrayPrinterInt (int inputArray[], int arrayLength) {

    for (int i = 0; i < arrayLength; i++) {

        cout << inputArray[i] << endl;
    }
}

void arrayPrinterStr (string inputArray[], int arrayLength) {

    for (int i = 0; i < arrayLength; i++) {

        cout << inputArray[i] << endl;
    }
}

//-----Problem 2:

void randomArray (int inputArray[], int arrayLength) {

    random_device(random);
    uniform_int_distribution <int> arrayGen(1,99);

    for (int i = 0; i < arrayLength; i++) {

        int storeRandom = arrayGen(random);
        inputArray[i] = storeRandom;
    }
}

//-----Problem 3:

void strArrSort (string inputArray[], int arrayLength) {

    int localArray[arrayLength];
    int localCast, storeTemp;

    for (int i = 0; i < arrayLength; i++) {

        localArray[i] = stoi(inputArray[i]);
    }

    for (int i = 0; i < arrayLength; i++) {

        for (int j = 0; j < arrayLength; j++) {

            if (localArray[i] < localArray[j]) {

                storeTemp = localArray[i];
                localArray[i] = localArray[j];
                localArray[j] = storeTemp;
            }
        }
    }

    for (int i = 0; i < arrayLength; i++) {

        inputArray[i] = to_string(localArray[i]);
    }
}

//-----Problem 4:

int largestElement (int inputArray[], int arrayLength) {

    int storeLargest = 0;

    for (int i = 0; i < arrayLength; i++) {

        if (inputArray[i] > storeLargest) {

            storeLargest = inputArray[i];
        }
    }
    return storeLargest;
}

//-----Problem 5:

double arrayAvg (int inputArray[], int arrayLength) {

    double sumD, avgC;
    int sum = 0;

    for (int i = 0; i < arrayLength; i++) {

        sum += inputArray[i];
    }
    //Explicit necessary?
    sumD = static_cast<double>(sum);
    avgC = static_cast<double>(arrayLength);
    return sumD / avgC;
}

//-----Problem 6:

bool arraySumIndex (int inputArray[], int arrayLength, int targetInteger) {

    int indexi, indexj;

    for (int i = 0; i < arrayLength; i++) {

        for (int j = i + 1; j < arrayLength; j++) {

            indexi = inputArray[i];
            indexj = inputArray[j];

            if (indexi + indexj == targetInteger) {

                cout << format("({}, {})",i,j) << endl;
                return true;
            }
        }
    }
    cout << format("(-1, -1)") << endl;
    return false;
}

//-----Problem 7:

int arrayMultSum (int arrayOne[], int arrayTwo[], int arrayLength) {

    int sum = 0;

    for (int i = 0; i < arrayLength; i++) {

        sum += arrayOne[i] * arrayTwo[i];
    }
    return sum;
}

//-----Problem 8:

int elementDiff (int inputArray[], int arrayLength) {

    int storeSmall; //Do not initialize min or else 0 < i is always true.
    int storeLarge = 0;

    //Find smallest
    for (int i = 0; i < arrayLength; i++) {

        if (inputArray[i] < storeSmall) {

            storeSmall = inputArray[i];
        }
    }
    //Find largest
    for (int i = 0; i < arrayLength; i++) {

        if (inputArray[i] > storeLarge) {

            storeLarge = inputArray[i];
        }
    }
    return (storeLarge - storeSmall);
}

//-----Problem 9:

bool arrayDuplicate (int inputArray[], int arrayLength) {

    int storeI = 0;
    int storeJ = 0;

    for (int i = 0; i < arrayLength; i++) {

        storeI = inputArray[i];

        for (int j = i + 1; j < arrayLength; j++) {

            storeJ = inputArray[j];

            if (storeI == storeJ) {

                return true;
            }
        }
    }
    return false;
}

//-----Problem 10:

int hammingWeight (int inputArray[], int arrayLength) {

    int hammingCount = 0;

    for (int i = 0; i < arrayLength; i++) {

        if (inputArray[i] == 1) {hammingCount++;}
    }
    return hammingCount;
}

//-----Problem 11:

int hammingDistance (int arrayOne[], int arrayTwo[], int arrayLength) {

    int hamm = 0;

    for (int i = 0; i < arrayLength; i++) {

        if (arrayOne[i] != arrayTwo[i]) {

            hamm++;
        }
    }
    return hamm;
}


int main() {

    int testArray[4] = {4,3,2,6};
    int testArray2[4] = {1,1,2,31};
    int binaryArray[6] = {0,1,0,1,1,1};
    int binaryArray2[6] = {0,0,0,0,1,0};
    string strArr[4] = {"1","2","5","4"};

    return 0;
}