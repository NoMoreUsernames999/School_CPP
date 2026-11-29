#include <iostream>
#include <string>
#include <format>
using namespace std;

int main() {

    string shapeInput;
    string shape = "#";
    bool shapeSelect;
    int shapeSize;

    do {

        cout << "What shape would you like to create? Valid inputs:\n";
        cout << "Triangle. Square.\n";
        cin >> shapeInput;

        if (shapeInput == "triangle") {

            shapeSelect = true;
            cout << "Enter the size of your shape: \n";
            cin >> shapeSize;
            break;
        }

        if (shapeInput == "square") {

            shapeSelect = false;
            cout << "Enter the size of your shape: \n";
            cin >> shapeSize;
            break;
        }

        cout << "Not a valid input.\n";

    } while (true);

    if (shapeSelect == true) {

        for (int i = 0; i < shapeSize; i++) {

            cout << shape << endl;
            shape += + "#";
        }

    } else {

        for (int i = 0; ; i++) {

            //

            for (int j = 0; ; j++) {

              //
            }
        }
    }

    return 0;

}