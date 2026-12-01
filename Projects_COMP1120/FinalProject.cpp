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
const int _score_count_length = 20;
//REMINDER: DO NOT SET TEXT ATTRIBUTE IN STREAM TO AVOID RETURN VALUE CAUGHT IN STREAM OUTPUT.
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


//=============================

//NOTES DELETE:

//Input stepScale. Divide step by 20 to scale value range to chart size.
// Print an error label +- stepScale (rounded up) for accuracy.
//Y labels are printed every 4 rows. Scaled to the step. I.e chart height is Y 20. Max column is 30. Step scales to
// 1.5. Y label printed is row times step. Row 4 prints as 6, row 20 as 30. Leave buffer room of 1-2 rows at top of chart.
//X is measured in steps of 5 and labeled in steps of 10. One column width is minimum 4 spaces (2 char + buffer either end).
//Score counts array length has const fixed length of 19 (20 elements).

/* TODO:
 * Create function to get step value.
 * Create function to sort data input array in ascending order (incporate into function for getting max for dual purpose?).
 * Create function to iterate sorted array and increment scoreCount array element by appropriate position based on
 * threshold to count number of scores within each threshold range (later extend if needed, with functions reading
 * score dist data, such as n count of scores above 70, etc).
 * Create function to calculate the mean of the data set, and set the multilier variable for normal dist.
 * Create function to return state of whether data set mathces the 1-2-3 distribution range from mean.
 * Create function to check the skew of the data set about the mean.
 * Create function to calculate the other stat values.
 * Finish function for printing the labels and data table below graph.
 */




//==========Calculation Utilities==========


/**
 * Function gets the element with the largest value.
 * @return scoreCounts[n_MAX].
 */
int getMaxElement (int scoreCounts[], int arrLength) {

    int storeMax = 0;

    for (int i = 0; i < arrLength; i++) {
        if (storeMax < scoreCounts[i]) {
            storeMax = scoreCounts[i];
        }
    }
    return storeMax;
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
void printChartFoot (int yLabelBuffer, bool isBufferRow) {

    if (isBufferRow == false) {
        /*char charFill;
        //cout << setw(yLabelBuffer + 3) << "| "; //Alignment offset.
        cout << setw(yLabelBuffer + 3) << "  ";
        for (int i = 1; i * _chart_width_mult <= _chart_width; i++) {
            if (i % 2 != 0) {
                //cout << setw(_chart_width_mult) << "|";
                cout << setw(_chart_width_mult) << " ";
                continue;
            }
            switch (i) {
                case 2: charFill = 'F'; break;
                case 12: charFill = 'D'; break;
                case 14: charFill = 'C'; break;
                case 16: charFill = 'B'; break;
                case 18: charFill = 'A'; break;
                default: charFill = ' ';
            }
            SetConsoleTextAttribute(hConsole, _blue_null);
            //cout << format("{:^{}}", charFill, _chart_width_mult - 1);
            cout << format("{:^{}}", charFill, _chart_width_mult);
            SetConsoleTextAttribute(hConsole, _white_null);
            //cout << '|';
        }
        cout << endl;*/
    } else {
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
 * Handles all logic for printing chart/ graph.
 * @param scoreCounts: Pass array of score counts.
 * @param stepScale: Pass scoreCounts[n_MAX] / 20.
 * @param scaleMax: Pass scoreCounts[n_MAX].
 */
void printChart (int scoreCounts[], int arrLength, double stepScale, int scaleMax) {
    //Remove unnecessary arrLength if not used ^

    int yLabelBuffer = 6; //Make global constant.
    double yLabel = scaleMax;
    bool validElement;
    bool isLabelRow;

    cout << setw(yLabelBuffer + 2) << ""; //Alignment offset.
    SetConsoleTextAttribute(hConsole, _black_teal);
    cout << format("{:^{}}", "Score Distribution", _chart_width) << endl << endl;
    SetConsoleTextAttribute(hConsole, _white_null);
    printChartHead(yLabelBuffer, false);
    printChartHead(yLabelBuffer, true);

    for (int i = _chart_height; i > 0; i--) {
        if (i % 4 == 0) {
            SetConsoleTextAttribute(hConsole, _blue_null);
            cout << format("{:>{}.2f}", yLabel, yLabelBuffer);
            SetConsoleTextAttribute(hConsole, _white_null);
            cout << " |";
            isLabelRow = true;
        } else {
            cout << format("{:>{}} |", "", yLabelBuffer);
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
    printChartHead(yLabelBuffer, false);
    printChartFoot(yLabelBuffer, true);
    printChartFoot(yLabelBuffer, false);
}

void printData () {


}


//==============================

int main() {

    int testArray[_score_count_length] = {0,3,6,4,0,0,0,6,12,46,8,6,10,15,11,7,1,0,0,0};

    int storeTest = getMaxElement(testArray, _score_count_length);
    printChart(testArray, _score_count_length, 2.3, storeTest);

    return 0;
}