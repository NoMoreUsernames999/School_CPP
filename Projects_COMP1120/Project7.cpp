#include <iostream>
#include <string>
#include <random>
#include <format>
#include <iomanip>
using namespace std;


//-----Cards-----


void arrayPrinter (string inputArray[], int arrayLength) {

    for (int i = 0; i < arrayLength; i++) {
        cout << inputArray[i] << endl;
    }
}

//remove utility
void arrayPrinterInt (int inputArray[], int arrayLength) {

    for (int i = 0; i < arrayLength; i++) {
        cout << inputArray[i] << endl;
    }
}

void deckBuilder (string inputArray[]) {

    string faceRank;
    string suit;
    string localStore;
    int cardPos = 0;

    for (int i = 1; i <= 4; i++) {
        switch (i) {
            case 1: suit = "diamonds"; break;
            case 2: suit = "hearts"; break;
            case 3: suit = "spades"; break;
            case 4: suit = "clubs"; break;
        }
        for (int j = 1; j <= 13; j++) {
            switch (j) {
                case 1: faceRank = "Ace"; break;
                case 11: faceRank = "Jack"; break;
                case 12: faceRank = "Queen"; break;
                case 13: faceRank = "King"; break;
                default: faceRank = to_string(j); break;
            }
            localStore = faceRank + " of " += suit;
            inputArray[cardPos] = localStore;
            cardPos++;
        }
    }
}

int dynRandom (int min, int max) {

    random_device(random);
    uniform_int_distribution <int> ranGen(min,max);
    int storeRandom = ranGen(random);
    return storeRandom;
}

void fisherYatesShuffle (string inputArray[], int arrayLength) {

    string localArray[arrayLength];
    string elementStoreA, elementStoreB, elementStoreC;
    int storeRandom;

    for (int i = 0; i < arrayLength; i++) {
        if (dynRandom(1,2) == 1) {
            storeRandom = dynRandom(i,51); //Deck count of 52 - 1 for index pos.
            elementStoreA = inputArray[i];
            inputArray[i] = inputArray[storeRandom];
            inputArray[storeRandom] = elementStoreA;
        }
    }
}


//-----Counting Chickens-----


bool isUpper (string inputStr, int index) {
    if (inputStr[index] > 64 && inputStr[index] < 91) {
        return true;
    }
    return false;
}

void charCount (string quote) {

    int stringLength = quote.length();
    int alphabetMap[26] = {};
    int indexOffset = 97;
    int caseOffset = 32;
    int setIndex;
    char charStore;
    bool alpha;

    for (int i = 0; i < stringLength; i++) {
        alpha = isalpha(quote[i]);
        if (alpha == true) {
            if (isUpper(quote,i) == true) {
                caseOffset = 32;
            } else {
                caseOffset = 0;
            }
            setIndex = quote[i] + caseOffset - indexOffset;
            alphabetMap[setIndex] = alphabetMap[setIndex] + 1;
            //cout << "DEBUG INDEX " << setIndex << ": " << alphabetMap[setIndex] << endl;
        }
    }
    //I'm hoping this is what you meant by 1 loop to obtain the counts, because technically they've already been obtained...

    cout << format("{:-^27}","") << endl;
    cout << format("|{:^12}|{:^12}|","Character:","Occurrence:") << endl;
    cout << format("{:-^27}","") << endl;
    for (int i = 0; i < 26; i++) {
        if (alphabetMap[i] > 0) {
            charStore = i + indexOffset;
            cout << format("|{:^12}|{:^12}|", charStore, alphabetMap[i]) << endl;
            cout << format("{:-^27}","") << endl;
        }
    }
}


//-----Array Merge-----


//I know a zipper merge was probably the intended solution, but it doesn't account for things like {1,2,3} <==> {15,0}.
void arrayMerge (int mergedArray[], int array1[], int length1, int array2[], int length2, int array3[], int length3) {

    int totalLength = length1 + length2 + length3;
    int store;
    int indexer = 0;

    for (int i = 0; i < totalLength; i++) {
        if (i < length1) {
            mergedArray[indexer] = array1[i];
            indexer++;
        }
        if (i < length2) {
            mergedArray[indexer] = array2[i];
            indexer++;
        }
        if (i < length3) {
            mergedArray[indexer] = array3[i];
            indexer++;
        }
        if (i > length1 && i > length2 && i > length3) {
            break;
        }
    }

    for (int i = 0; i < totalLength; i++) {
        for (int j = i + 1; j < totalLength; j++) {
            if (mergedArray[i] > mergedArray[j]) {
                store = mergedArray[i];
                mergedArray[i] = mergedArray[j];
                mergedArray[j] = store;
            }
        }
    }
}


int main() {

    string deck[52];
    int testMerge[10] = {};
    int test1[2] = {0,6};
    int test2[5] = {1,2,3,5,15};
    int test3[3] = {4,5,7};
/*delete
    deckBuilder(deck, 52);
    fisherYatesShuffle(deck,52);
    fisherYatesShuffle(deck,52);
    arrayPrinter(deck,52);

    arrayPrinterInt(testMerge, 15);
    arrayMerge(testMerge, test1, test2, test3, 5);
    arrayPrinterInt(testMerge, 15);

    string quote = "Voila! In View, a humble Vaudevillian Veteran, cast Vicariously as both Victim and Villain by the Vicissitudes of fate. "
    "This Visage, no mere Veneer of Vanity, is a Vestige of the Vox populi, now Vacant, Vanished. "
    "However, this Valorous Visitation of a bygone Vexation stands Vivified, "
    "and has Vowed to Vanquish these Venal and Virulent Vermin Vanguarding Vice and Vouchsafing the Violently Vicious and Voracious Violation of Volition. "
    "The only Verdict is Vengeance; "
    "a Vendetta held as a Votive, not in Vain, for the Value and Veracity of such shall one day Vindicate the Vigilant and the Virtuous. "
    "[laughter] "
    "Verily, this Vichyssoise of Verbiage Veers most Verbose, so let me simply add that it's my very good honor to meet you and you may call me V.";
*/
    string test = "Seven servants slayed soothsayers seditiously.";
    string testStr2 = "Forget the promise of progress and understanding, for in the grim darkness of the far future there is only war."
    " There is no peace amongst the stars, only an eternity of carnage and slaughter, and the laughter of thirsting gods.";
    charCount(test);

    return 0;
}