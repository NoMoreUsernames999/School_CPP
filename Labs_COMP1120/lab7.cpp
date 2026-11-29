#include <iostream>
#include <string>
#include <format>
using namespace std;

int main() {

    int loopCount = 0;
    bool loopExit = false;
    string charSuffix = "!";
    string userInput;

    do {

        switch (loopCount) {
            case 0: cout << "Say yes.\n"; break;
            case 1: cout << "Please say yes.\n"; break;
            case 2: cout << "Just say yes.\n"; break;
            case 3: cout << "Come on, say yes.\n"; break;
            case 4: cout << "Just. Say. Yes\n"; break;
        }

        cin >> userInput;

        if (loopCount >= 4) {

            cout << format("SAY YES{}",charSuffix) << endl;
            charSuffix += '!';
        }

        if (userInput == "yes") {
            loopExit = true;
        }

        loopCount++;
    } while (loopExit == false);

    return 0;
}