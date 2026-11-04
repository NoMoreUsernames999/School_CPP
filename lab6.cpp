#include <format>
#include <iostream>
#include <string>
using namespace std;

int main()
{

    //Ask for four runners names and times. print order of finishers 1-3 with their times.
    // n first place, with a time of X, NAME! Assume no ties

    //Assign name to time pairs.
    //Sort by value.
    //Delete notes before submit.

    int runnerTime1, runnerTime2, runnerTime3, runnerTime4;
    string runnerName1, runnerName2, runnerName3, runnerName4;

    cout << "Enter the name of a runner: \n";
    cin >> runnerName1;
    cout << "Enter their time: \n";
    cin >> runnerTime1;
    cout << "Enter the name of a runner: \n";
    cin >> runnerName2;
    cout << "Enter their time: \n";
    cin >> runnerTime2;
    cout << "Enter the name of a runner, then their time: \n";
    cin >> runnerName3;
    cout << "Enter their time: \n";
    cin >> runnerTime3;
    cout << "Enter the name of a runner, then their time: \n";
    cin >> runnerName4;
    cout << "Enter their time: \n";
    cin >> runnerTime4;

    //Never use nested if branches again
    if (runnerTime1 < runnerTime2 && runnerTime1 < runnerTime3 && runnerTime1 < runnerTime4)
    {
        if (runnerTime2 < runnerTime3 && runnerTime2 < runnerTime4)
        {
            if (runnerTime3 < runnerTime4)
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                //1234
            } else
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
                //1243
            }
        } else if (runnerTime3 < runnerTime4 && runnerTime3 < runnerTime2)
        {
            if (runnerTime4 < runnerTime2)
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
                //1342
            } else
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                //1324
            }

        } else
        {
            if (runnerTime2 < runnerTime3)
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                //1423
            } else
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                //1432
            }
        }
    } else if (runnerTime2 < runnerTime3 && runnerTime2 < runnerTime4)
    {
        if (runnerTime1 < runnerTime3 && runnerTime1 < runnerTime4)
        {
            if (runnerTime3 < runnerTime4)
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                //2134
            } else
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
                //2143
            }
        } else if (runnerTime3 < runnerTime1 && runnerTime3 < runnerTime4)
        {
            if (runnerTime4 < runnerTime1)
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
                //2341
            } else
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                //2314
            }
        }
    } else if (runnerTime3 < runnerTime4)
    {
        if (runnerTime1 < runnerTime2 && runnerTime1 < runnerTime4)
        {
            if (runnerTime4 < runnerTime2)
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
                //3142
            } else //What have I done
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                //3124
            }
        } else if (runnerTime4 < runnerTime2)
        {
            cout << format("And in first place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
            cout << format("And in second place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
            cout << format("And in third place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
            //3421
        } else
        {
            cout << format("And in first place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
            cout << format("And in second place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
            cout << format("And in third place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
            //3412
        }

    } else
    {
        if (runnerTime1 < runnerTime2 && runnerTime1 < runnerTime3)
        {
            if (runnerTime3 < runnerTime2)
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
                //4132
            } else
            {
                cout << format("And in first place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
                cout << format("And in second place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
                cout << format("And in third place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
                //4123
            }
        } else if (runnerTime3 < runnerTime2)
        {
            cout << format("And in first place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
            cout << format("And in second place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
            cout << format("And in third place, with a time of {}, {}!", runnerTime2,runnerName2) << endl;
            //4321
        } else
        {
            cout << format("And in first place, with a time of {}, {}!", runnerTime4,runnerName4) << endl;
            cout << format("And in second place, with a time of {}, {}!", runnerTime3,runnerName3) << endl;
            cout << format("And in third place, with a time of {}, {}!", runnerTime1,runnerName1) << endl;
            //4312
        }

    }

//kill me now
    return 0;
}