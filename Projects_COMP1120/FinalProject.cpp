#include <format>
#include <iostream>
#include <string>
#include <iomanip>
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
//Do not set to value greater than 4 if running within IDE, due to console 80 char limit.
//Must be greater than 2.
const int _chart_width_mult = 4;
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
const int _COLOURS = -1; //Null, tag lookup.
const int _white_null = 7;
const int _blue_null = 9;
const int _green_null = 10;
const int _red_null = 12;
const int _black_teal = 48;
const int _green_green = 34;
const int _yellow_yellow = 102;


//=============================


//Input stepScale, if the input is 20 or less, set step to 1. Otherwise divide step by 20. Each value of step is
// one vertical character to print. With decimal values, round to nearest int. Only print y labels every other.
// Print an error label +- accuracy.

//Y labels are printed every 4 rows. Scaled to the step. I.e chart height is Y 20. Max column is 30. Step scales to
// 1.5. Y label printed is row times step. Row 4 prints as 6, row 20 as 30. Leave buffer room of 1-2 rows at top of chart.

//X is measured in steps of 5 and labeled in steps of 10. One column width is 3 spaces (char + buffer either end).

//Maintain scale at 10. Round up the step.
//Printing graph, divide column count by the step. check if array element count for a column is equal to or greater than
// the row level times the step. If so, print a character there.

//Score counts array length has const fixed length of 19 (20 elements).

//IMPORTANT:
// Split printing to properly colour different parts of stream output.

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
 * Function gets the element with the largest value.
 * @return scoreCounts[i] MAX.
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

/**
 * Sets console text colour.
 * @param colourIndex: Pass enum colour constant.
 */
void textColour(int colourIndex) {


}
/**
 * Prints the graph's ASCII art of the top and bottom.
 * @param yLabelBuffer: Pass y axis label buffer to insure alignment.
 * @param isBufferRow: True to print a blank row for readability.
 */
void printChartHF (int yLabelBuffer, bool isBufferRow) {

    if (isBufferRow == false) {
        //cout << format("{:>{}} |{}|", "", yLabelBuffer, format("{:-^{}}", "", _chart_width)) << endl;
        cout << format("{:>{}} |{:-^{}}|", "", yLabelBuffer, "", _chart_width) << endl;
    } else {
        cout << format("{:>{}} |{:^{}}|", "", yLabelBuffer, "", _chart_width) << endl;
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
            cout << format("-{:#^{}}-", "", _chart_width_mult - 2);
        } else {
            cout << format(" {:#^{}} ", "", _chart_width_mult - 2);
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

    printChartHF(yLabelBuffer, false);
    printChartHF(yLabelBuffer, true);

    for (int i = _chart_height; i > 0; i--) {
        if (i % 4 == 0) {

            //=======================FIX THIS SHIT=============================

            SetConsoleTextAttribute(hConsole, 0);
            cout << format("{:>{}.2f} |", yLabel, yLabelBuffer);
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
    printChartHF(yLabelBuffer, false);
}

int main() {

    int testArray[_score_count_length] = {0,3,6,4,0,0,0,6,12,46,8,6,10,15,11,7,1,0,0,0};

    int storeTest = getMaxElement(testArray, _score_count_length);
    printChart(testArray, _score_count_length, 2.3, storeTest);

    return 0;
}