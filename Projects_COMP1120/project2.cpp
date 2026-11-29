#include <format>
#include <iostream>
#include <random>
using namespace std;

int main()
{
    //-----Simon Says-----

    string simonState, userInput, question;
    random_device rd;
    uniform_int_distribution<int> simon(0, 1);
    uniform_int_distribution<int> questions(0, 5);
    int simonSays = simon(rd);
    int questionChoice = questions(rd);

    //Set print string to match command state if simon is true, and omit if not.
    if (simonSays == 1)
    {
        simonState = "Simon says ";
    } else
    {
        simonState = "";
    }

    //Set a random print string of a command.
    switch (questionChoice)
    {
        case 0: question = "spin around"; break;
        case 1: question = "jump"; break;
        case 2: question = "lie down"; break;
        case 3: question = "bark"; break;
        case 4: question = "do nothing"; break;
        case 5: question = "cha cha real smooth"; break;
        default: cout << "Error. Something went wrong, Simon fell asleep...\n";
    }

    cout << format("{}{}", simonState, question) << endl;
    //Don't use cin.ignore() as it will require hitting enter twice
    // for empty strings.
    getline(cin, userInput);

    if (simonSays == 1)
    {
        if (userInput == question)
        {
            cout << "You win!\n";
        } else
        {
            cout << "You didn't follow the command. You lost!\n";
        }
    } else if (userInput == "") //Normally would use .empty() method, not yet covered String class?
    {
        cout << "You win!\n";
    } else
    {
        cout << "Simon didn't say! You lose!\n";
    }

    //-----Ice Cream-----

    string vanilla, chocolate, strawberry;
    int permutations = 0;

    /*
     * Reminder: For binary permutation problems, use switch statments against
     * numerical increments. Significantly simplifies.
     * Permutations with repetition = m^n, where m = states and n = objects.
     * If branches = factorial for m = 2.
     * Look into others?
     */

    //Remove notes:
    //TTT   +5+2+1=8
    //TTF   +5+2-1=6
    //TFT   +5-2+1=4
    //TFF   +5-2-1=2
    //FTT   -5+2+1=-2
    //FTF   -5+2-1=-4
    //FFT   -5-2+1=-6
    //FFF   -5-2-1=-8

    //Cascading switch. Increment 5 for first question, 2 for second, 1 for third.
    cout << "Do you like vanilla ice cream?\n";
    cin >> vanilla;

    if (vanilla == "yes")
    {
        permutations += 5;
    } else
    {
        permutations -= 5;
    }

    cout << "Do you like chocolate ice cream?\n";
    cin >> chocolate;

    if (chocolate == "yes")
    {
        permutations += 2;
    } else
    {
        permutations -= 2;
    }

    cout << "Do you like strawberry ice cream?\n";
    cin >> strawberry;

    if (strawberry == "yes")
    {
        permutations += 1;
    } else
    {
        permutations -= 1;
    }

    switch (permutations)
    {
        case 8: cout << "VVV CCC SSS\nVVV CCC SSS\nVVV CCC SSS\n"; break;
        case 6: cout << "VVV CCC VVV\nVVV CCC VVV\nVVV CCC VVV\n"; break;
        case 4: cout << "VVV VVV SSS\nVVV VVV SSS\nVVV VVV SSS\n"; break;
        case 2: cout << "VVV VVV VVV\nVVV VVV VVV\nVVV VVV VVV\n"; break;
        case -2: cout << "CCC CCC SSS\nCCC CCC SSS\nCCC CCC SSS\n"; break;
        case -4: cout << "CCC CCC CCC\nCCC CCC CCC\nCCC CCC CCC\n"; break;
        case -6: cout << "SSS SSS SSS\nSSS SSS SSS\nSSS SSS SSS\n"; break;
        case -8: cout << "No ice cream?\n"; break;
        default: cout << "Error!\n";
    }

    //-----Quadratic Formula-----

    double a, b, c, discriminantP1, discriminantP2, discriminantTotal, squareRoot, xOne, xTwo;
    bool complexState = false;

    cout << "Enter three value for a, b, and c (one after the other) to calculate its quadratic: \n";
    cin >> a;
    cin >> b;
    cin >> c;

    discriminantP1 = pow(b,2);
    discriminantP2 = 4 * a * c;
    discriminantTotal = discriminantP1 - discriminantP2; //Check if discriminant is negative.

    if (discriminantP2 > discriminantP1) {

        //If discriminant is negative, change the difference to positive
        // before taking root.
        discriminantTotal = discriminantTotal * -1;
        complexState = true;
    }

    squareRoot = sqrt(discriminantTotal);
    xOne = (-b + squareRoot) / (2 * a);
    xTwo = (-b - squareRoot) / (2 * a);

    if (complexState == true) {

        //Split values for representing complex form and perform equivalent operation to above.
        squareRoot /= (2 * a);
        xOne = -b / (2 * a);
        cout << format("There are two distinct complex solutions to the equation {}x^2 + {}x + {} = 0, "
            "they are:\n{:.3f} + {:.3f}i and {:.3f} - {:.3f}i\n", a, b, c, xOne, squareRoot, xOne, squareRoot) << endl;
    } else if (discriminantTotal == 0) {

        cout << format("There is one distinct solution to the equation {}x^2 + {}x + {} = 0, "
            "it is:\n {:.3f}\n", a, b, c, xOne) << endl;
    } else {

        cout << format("There are two distinct solutions to the equation {}x^2 + {}x + {} = 0, "
            "they are:\n{:.3f} and {:.3f}\n", a, b, c, xOne, xTwo) << endl;
    }

    return 0;
}