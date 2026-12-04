#include <format>
#include <iostream>
#include <string>
#include <iomanip>
#include <random>
#include <windows.h>
using namespace std;


//==========GLOBAL==========


/**
 * Const scale for the internal graph, not the total chart size.
 */
const int _chart_height = 20;
/**
 * Const scale for the internal graph. Sets the horizontal scale for readability.
 */
//Do not set to value greater than 5 if running within IDE, due to console 80 char limit.
//Must be 4 or greater.
const int _chart_width_mult = 5;
/**
 * Const scale for the internal graph, not the total chart size.
 */
const int _chart_width = _chart_height * _chart_width_mult;
//Size for score count array.
const int _score_count_length = 20;
//Buffer for y axis data labels. Move to global getInt to auto set from max label length?
const int _y_label_buffer = 6;
//Accuracy placeholder value?
const double _sd_acc = 0.05;
//REMINDER: DO NOT SET TEXT ATTRIBUTE IN STREAM TO AVOID BOOL RETURN VALUE CAUGHT IN STREAM OUTPUT.
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);


//==========UTILITIES==========


//Colour format: _TEXT_BACKGROUND
/**
 * Available colours:\n
 * _white_null\n
 * _blue_null\n
 * _green_null\n
 * _red_null\n
 * _black_teal\n
 * _green_green\n
 * _yellow_yellow
 */
const int _COLOURS = -1; //Dummy, tag lookup.
const int _white_null = 7;
const int _blue_null = 9;
const int _green_null = 10;
const int _red_null = 12;
const int _black_teal = 48;
const int _green_green = 34;
const int _yellow_yellow = 102;

/**
 * Function for generating a random int using uniform dist.
 * @param min Minimum random range.
 * @param max Maximum random range.
 * @return Rand min-max.
 */
int dynRandom (int min, int max) {

    random_device(random);
    uniform_int_distribution <int> generate(min,max);
    int randomInt = generate(random);
    return randomInt;
}

/**
 * Utility to fill array with random int elements for testing.
 * @param inputArray Array to fill.
 * @param ranMin Min to use in random range.
 * @param ranMax Max to use in random range.
 */
void fillArray (int inputArray[], int arrLength, int ranMin, int ranMax) {

    for (int i = 0; i < arrLength; i++) {
        inputArray[i] = dynRandom(ranMin, ranMax);
    }
}

//Return absolute value of input.
double absolute (double input) {
    if (input < 0) {
        input *= -1;
    }
    return input;
}


/* TODO:
 * Create function to return state of whether data set mathces the 1-2-3 distribution range from mean.
 */

//==========Calculation Utilities==========


/**
 * Function sorts the array in ascending order.
 */
void sortArray (int inputArray[], int arrLength) {

    int parkSort;

    for (int i = 0; i < arrLength; i++) {
        for (int j = i + 1; j < arrLength; j++) {
            if (inputArray[j] < inputArray[i]) {
                parkSort = inputArray[i];
                inputArray[i] = inputArray[j];
                inputArray[j] = parkSort;
            }
        }
    }
}

/**
 * Iterate over an array and return the min or max int member.
 * @return inputArray[isMAX: n_MAX, !isMAX: n_MIN].
 */
int getMinMax (int inputArray[], int arrLength, bool isMax) {

    int store;

    if (isMax == true) {
        store = 0;
        for (int i = 0; i < arrLength; i++) {
            if (store < inputArray[i]) {
                store = inputArray[i];
            }
        }
    } else {
        store = 100;
        for (int i = 0; i < arrLength; i++) {
            if (store > inputArray[i]) {
                store = inputArray[i];
            }
        }
    }
    return store;
}

/**
 * Function to calculate step scale of the graphed data.
 * @param maxElement Pass max int member from score counts array, NOT data set.
 * @return Step value to scale graph by.
 */
double getStepScale (int maxElement) {

    double doubleHeight = static_cast <double>(_chart_height);
    return maxElement / doubleHeight;
}

/**
 * Iterates inputArray to store counts to score array to determine # of scores within each threshold.
 * @param inputArray The array that stores the data set.
 * @param scoreCounts The array that stores the counts of score ranges from the data set.
 */
void genData (int inputArray[], int arrLength, int scoreCounts[]) {

    int readElement, storeDiv;

    for (int i = 0; i < arrLength; i++) {
        //Read element from data set array and convert it to an index for array access:
        //Starting from 0, if below the next multiple of 5 via int division, take that result - 1.
        //If above the next multiple of 5 via modular division, undo the difference.
        //Maintains alignment with an array[20] for intervals of 5. Increment scoreCounts for each threshold of scores.
        readElement = inputArray[i];
        storeDiv = (readElement / 5) - 1;
        if (readElement % 5 > 0) {
            storeDiv++;
        }
        scoreCounts[storeDiv]++;

        //Delete 'if' chain if above works.
       /* if (inputArray[i] < 6) {
            scoreCounts[0] += 1;
        } else if (inputArray[i] < 11) {
            scoreCounts[1] += 1;
        } else if (inputArray[i] < 16) {
            scoreCounts[2] += 1;
        } else if (inputArray[i] < 21) {
            scoreCounts[3] += 1;
        } else if (inputArray[i] < 26) {
            scoreCounts[4] += 1;
        } else if (inputArray[i] < 31) {
            scoreCounts[5] += 1;
        } else if (inputArray[i] < 36) {
            scoreCounts[6] += 1;
        } else if (inputArray[i] < 41) {
            scoreCounts[7] += 1;
        } else if (inputArray[i] < 46) {
            scoreCounts[8] += 1;
        } else if (inputArray[i] < 51) {
            scoreCounts[9] += 1;
        } else if (inputArray[i] < 56) {
            scoreCounts[10] += 1;
        } else if (inputArray[i] < 61) {
            scoreCounts[11] += 1;
        } else if (inputArray[i] < 66) {
            scoreCounts[12] += 1;
        } else if (inputArray[i] < 71) {
            scoreCounts[13] += 1;
        } else if (inputArray[i] < 76) {
            scoreCounts[14] += 1;
        } else if (inputArray[i] < 81) {
            scoreCounts[15] += 1;
        } else if (inputArray[i] < 86) {
            scoreCounts[16] += 1;
        } else if (inputArray[i] < 91) {
            scoreCounts[17] += 1;
        } else if (inputArray[i] < 96) {
            scoreCounts[18] += 1;
        } else {
            scoreCounts[19] += 1;
        }*/
    }
}

//Return the average of the array's int elements.
double getMean (int inputArray[], int arrLength) {

    double total = 0;

    for (int i = 0; i < arrLength; i++) {
        total += inputArray[i];
    }
    return total / static_cast<double>(arrLength);
}

//Return median of int array. MUST BE SORTED.
double getMedian (int inputArray[], int arrLength) {

    double median;

    //Find median.
    if (arrLength % 2 == 0) {
        median = (inputArray[arrLength / 2 - 1] + inputArray[arrLength / 2]) / 2.0;
    } else {
        median = inputArray[arrLength / 2];
    }
    return median;
}

/**
 * Should be called only after verifying data is not flat or bi-modal.
 * @return Return whether data the values are pulled from is skewed or symmetrical.
 */
string getSkew (double median, double mean, double sd) { //Change to get bias to test for all distributions?

    if (sd * _sd_acc > absolute(mean - median)) {
        return "symm";
    }
    if (median > mean) {
        return "negative";
    }
    if (median < mean) {
        return "positive";
    }
}

/**
 * Pass an int array to calculate SD and S^2 of its elements. Requires the array's mean.
 * @param returnSD: Returns the SD when true, else returns the variance.
 * @return The standard deviation or variance of the data set.
 */
double getSD (int inputArray[], int arrLength, double mean, bool returnSD) {

    double difference, sum;
    difference = 0.0, sum = 0.0;

    //Sigma = Sqrt([SUM(x - m)^2] / N)
    for (int i = 0; i < arrLength; i++) {
        difference = inputArray[i] - mean;
        sum += pow(difference, 2);
    }
    sum /= arrLength;
    if (returnSD == true) {
        return sqrt(sum);
    }
    return sum;
}

/**
 * Calculates data grouping for the SD 68/95/99.7 rule.
 * @param inputArray Pass a SORTED (ascending) data set array, NOT score counts.
 * @param sd Standard Deviation of the DATA SET array, NOT score counts.
 * @param mean Mean of the passed array's elements.
 * @return True if SD fits the graphed data.
 */
bool isNormal (int inputArray[], int arrLength, double sd, double mean) {

    //TODO 2: Improve efficiency.

    bool threshold = false;
    //Reduced SD thresholds slightly since data set is small, and nature of small ASCII chart introduces some error.
    //Revert? Unnecessary?
    const float sd68 = 0.65;
    const float sd95 = 0.92;
    const float sd99 = 0.967;
    double localMean;
    double median;
    int sd68Count, sd95Count, sd99Count;
    sd68Count = 0, sd95Count = 0, sd99Count = 0;
    int indexLeft, indexRight; //Find better way to count range?

    //Check thresholds for SD.
    for (int i = 0; i < arrLength; i++) {
        if (absolute(mean - inputArray[i]) <= sd) {
            sd68Count++;
        } else if (absolute(mean - inputArray[i]) <= sd * 2.0) {
            sd95Count++;
        } else if (absolute(mean - inputArray[i]) <= sd * 3.0) {
            sd99Count++;
        }
    }

    //Verify if all values fit.
    if (sd68Count / static_cast<double>(arrLength) >= sd68) {
        if (sd95Count / static_cast<double>(arrLength) >= sd95) {
            if (sd99Count / static_cast<double>(arrLength) >= sd99) {
                threshold = true;
            }
        }
    }

    //Thanks stackoverflow, I have no idea wtf any of this means. Also calculus apparently.
    /* SKEW CHECK (should be +- 0.5):
     *
     * (x - m)^3 / SD^3
     *
     * TAIL CHECK (should e +- 1.0):
     *
     * [(x - m)^4 / SD^4] - 3
     */

    /*
     * 1 SD (44.95 to 65.05)
     * 2 SD (34.90 to 75.10)
     * 3 SD (24.85 to 85.15)
     */
}


//==========Print Utilities==========


/**
 * Function tests whether each column of current row has graphable elements. Element magnitude of passed array
 * determines graphed column height.
 * @param row: Pass loop y axis index.
 * @param column: Pass loop x axis index.
 * @param stepScale: Pass scoreCounts[n_MAX] / 20.
 * @return True if row is <= scoreArray element.
 */
bool graphValue (int scoreCounts[], int row, int column, double stepScale) {

    if (row * stepScale <= scoreCounts[column]) {
        return true;
    }
    return false;
}

/**
 * Prints the graph's ASCII art of the header.
 * @param yLabelBuffer: Pass y axis label buffer to insure alignment.
 * @param isBufferRow: True to print a blank row for readability.
 */
void printChartHead (int yLabelBuffer, bool isBufferRow) {

    if (isBufferRow == false) {
        cout << format("{:>{}} |{:-^{}}|", "", yLabelBuffer, "", _chart_width) << endl;
    } else {
        cout << format("{:>{}} |{:^{}}|", "", yLabelBuffer, "", _chart_width) << endl;
    }
}

/**
 * Prints the graph's ASCII art of the footer.
 * @param yLabelBuffer: Pass y axis label buffer to insure alignment.
 * @param isBufferRow: True to print a blank row for readability.
 */
void printChartFoot (int yLabelBuffer) {

    int score = 0;
    cout << setw(yLabelBuffer + 3) << "| ";
    for (int i = 1; i * _chart_width_mult <= _chart_width; i++) {
        score += 5;
        //Skip odd count to only print scores in multiples of 10.
        if (i % 2 != 0) {
            cout << setw(_chart_width_mult) << "|";
            continue;
        }
        SetConsoleTextAttribute(hConsole, _blue_null);
        cout << format("{:^{}}", score, _chart_width_mult - 1);
        SetConsoleTextAttribute(hConsole, _white_null);
        cout << '|';

    }
    cout << endl;
}

/**
 * Prints the graphed columns.
 * @param isLabelRow: Pass state of row % 4.
 * @param validElement: Pass state of whether there is anything to graph (graphValue).
 */
void printChartElement (bool isLabelRow, bool validElement) {

    if (validElement == true) {
        if (isLabelRow == true) {
            //Pass chart width multi to set width of histogram, subtract 2 for space between columns.
            cout << '-';
            SetConsoleTextAttribute(hConsole, _green_green);
            cout << format("{:#^{}}", "", _chart_width_mult - 2);
            SetConsoleTextAttribute(hConsole, _white_null);
            cout << '-';
        } else {
            cout << ' ';
            SetConsoleTextAttribute(hConsole, _green_green);
            cout << format("{:#^{}}", "", _chart_width_mult - 2);
            SetConsoleTextAttribute(hConsole, _white_null);
            cout << ' ';
        }
    } else {
        if (isLabelRow == true) {
            cout << format("{:-^{}}", "", _chart_width_mult);
        } else {
            cout << format("{:^{}}", "", _chart_width_mult);
        }
    }
}

/**
 * Print a table containing statistics values from the graphed data.
 */
void printData (int min, int max, double mean, double median, int n, double variance, double sd, bool isNormal, string skew) {

    //Lotta bullshit to align this.
    int strL = 0;
    const int dataBuffer = 9;
    const int _labels_length = 9;
    int borderBuffer = dataBuffer + 4;
    string labels[_labels_length] =
        {"Minimum", "Maximum", "Mean", "Median", "N", "Variance", "Standard Deviation", "Normally Distributed", "Skew"};
    for (string n : labels) {
        if (strL < n.length()) {
            strL = n.length();
        }
    }

    cout << endl;
    cout << format("{:^{}} |{:-^{}}|", "", _y_label_buffer, "", strL + borderBuffer) << endl;
    for (int i = 0; i < _labels_length; i++) {
        cout << setw(_y_label_buffer) << "";
        cout << " |";
        SetConsoleTextAttribute(hConsole, _black_teal);
        cout << format("{:^{}}",labels[i], strL + 2);
        SetConsoleTextAttribute(hConsole, _white_null);
        switch (i) {
            case 0: cout << format("|{:>{}} |", min, dataBuffer) << endl;
                break;
            case 1: cout << format("|{:>{}} |", max, dataBuffer) << endl;
                break;
            case 2: cout << format("|{:>{}.2f} |", mean, dataBuffer) << endl;
                break;
            case 3: cout << format("|{:>{}.2f} |", median, dataBuffer) << endl;
                break;
            case 4: cout << format("|{:>{}} |", n, dataBuffer) << endl;
                break;
            case 5: cout << format("|{:>{}.2f} |", variance, dataBuffer) << endl;
                break;
            case 6: cout << format("|{:>{}.2f} |", sd, dataBuffer) << endl;
                break;
            case 7: cout << format("|{:>{}} |", isNormal, dataBuffer) << endl;
                break;
            case 8: cout << format("|{:>{}} |", skew, dataBuffer) << endl;
                break;
            default: cout << "SWITCH FAIL" << endl;
        }
        cout << format("{:^{}} |{:-^{}}|", "", _y_label_buffer, "", strL + borderBuffer) << endl;
    }
}

/**
 * Handles all logic for printing chart/ graph.
 * @param scoreCounts: Pass array of score counts.
 * @param stepScale: Pass scoreCounts[n_MAX] / 20.
 * @param scaleMax: Pass scoreCounts[n_MAX].
 */
void printChart (int scoreCounts[], double stepScale, int scaleMax) {

    double yLabel = scaleMax;
    bool validElement;
    bool isLabelRow;

    cout << setw(_y_label_buffer + 2) << ""; //Alignment offset.
    SetConsoleTextAttribute(hConsole, _black_teal);
    cout << format("{:^{}}", "Score Distribution", _chart_width) << endl << endl;
    SetConsoleTextAttribute(hConsole, _white_null);
    printChartHead(_y_label_buffer, false);
    printChartHead(_y_label_buffer, true);

    for (int i = _chart_height; i > 0; i--) {
        if (i % 4 == 0) {
            SetConsoleTextAttribute(hConsole, _blue_null);
            cout << format("{:>{}.2f}", yLabel, _y_label_buffer);
            SetConsoleTextAttribute(hConsole, _white_null);
            cout << " |";
            isLabelRow = true;
        } else {
            cout << format("{:>{}} |", "", _y_label_buffer);
            isLabelRow = false;
        }
        //Fix j to iterate the chart's width at a 1:n scale to match printed column width while remaining
        // within the bounds of the scores array since it's used to index into it.
        for (int j = 0; j * _chart_width_mult < _chart_width; j++) {
            validElement = graphValue(scoreCounts, i, j, stepScale);
            printChartElement(isLabelRow, validElement);
        }
        cout << '|' << endl;
        yLabel -= stepScale;
    }
    printChartHead(_y_label_buffer, false);
    printChartFoot(_y_label_buffer);
}


//==============================


int main() {

    const int arrayL = 120;
    int testArray[arrayL] = { //Test symmetric
        55, 56, 35, 36, 37, 38, 39, 40, 40, 41,
        42, 42, 43, 43, 44, 44, 44, 45, 45, 46,
        46, 46, 47, 47, 47, 48, 48, 48, 49, 49,
        49, 50, 50, 50, 50, 51, 51, 51, 51, 52,
        52, 52, 48, 28, 53, 53, 54, 54, 54, 54,
        56, 56, 56, 56, 57, 57, 57, 57, 58, 58,
        58, 59, 59, 59, 59, 55, 58, 53, 54, 61,
        61, 61, 62, 62, 62, 63, 63, 63, 64, 64,
        64, 65, 65, 66, 66, 66, 67, 67, 68, 68,
        69, 70, 70, 71, 72, 73, 74, 75, 77, 48,
        60, 65, 62, 55, 66, 68, 55, 52, 51, 63,
        48, 49, 56, 57, 58, 59, 64, 65, 35, 80

        //test left skew
        // 26, 29, 32, 34, 36, 38, 40, 42, 44, 46,
        // 48, 49, 51, 52, 54, 55, 56, 57, 58, 59,
        // 60, 61, 62, 63, 63, 64, 65, 65, 66, 66,
        // 67, 67, 68, 68, 69, 69, 70, 70, 70, 71,
        // 71, 71, 72, 72, 72, 72, 73, 73, 73, 73,
        // 74, 74, 74, 74, 75, 75, 75, 75, 75, 76,
        // 76, 76, 76, 76, 77, 77, 77, 77, 77, 78,
        // 78, 78, 78, 78, 79, 79, 79, 79, 79, 80,
        // 80, 80, 80, 80, 81, 81, 81, 81, 82, 82,
        // 82, 82, 83, 83, 83, 84, 84, 84, 85, 85

        //test right skew
        // 25, 25, 26, 26, 26, 27, 27, 27, 28, 28,
        // 28, 28, 29, 29, 29, 29, 30, 30, 30, 30,
        // 30, 31, 31, 32, 32, 32, 32, 41, 45, 46,
        // 32, 33, 33, 33, 33, 33, 34, 34, 34, 34,
        // 34, 36, 36, 36, 87, 86, 92, 91, 85, 86,
        // 37, 37, 37, 37, 38, 38, 38, 38, 39, 39,
        // 39, 41, 41, 41, 42, 42, 43, 51, 25, 32,
        // 43, 44, 44, 45, 45, 46, 47, 47, 48, 49,
        // 50, 51, 52, 53, 54, 55, 56, 58, 59, 61,
        // 62, 64, 66, 68, 70, 72, 74, 76, 78, 84
    };
    //int testArray2[1000] = {};
    //fillArray(testArray2, 1000, 25, 95);
    sortArray(testArray, arrayL);
    int scoreCounts[_score_count_length] = {};

    genData(testArray, arrayL, scoreCounts);

    double mean = getMean(testArray, arrayL);
    double median = getMedian(testArray, arrayL);
    double sd = getSD(testArray, arrayL, mean, true);
    int max = getMinMax(scoreCounts, _score_count_length, true);
    double step = getStepScale(max);
    printChart(scoreCounts, step, max);
    //cout << getSkew(median, mean, SD) << endl;
    //cout << absolute(mean - median) << endl;

    //int testi[8] = {23,25,28,22,26,24,27,21};
    //cout << getSD(testi,8,24.5, true);

    printData(5, max, mean, median, arrayL, 6, sd, false, "positive");

    //DELETE TESTING:
    cout << "DEBUG:" << endl;
    int sd68Count = 0;
    int sd95Count = 0;
    int sd99Count = 0;
    for (int i = 0; i < arrayL; i++) {
        if (absolute(mean - testArray[i]) <= sd) {
            sd68Count++;
        } else if (absolute(mean - testArray[i]) <= sd * 2.0) {
            sd95Count++;
        } else if (absolute(mean - testArray[i]) <= sd * 3.0) {
            sd99Count++;
        }
    }
    cout << sd68Count / 120.0 << endl << sd95Count / 120.0 << endl << sd99Count / 120.0 << endl;

    return 0;
}