#include <iostream>
#include <string>
#include <random>
#include <format>
#include <iomanip>
using namespace std;

int notMain()
{
    //-----1: Pina Colada-----

    string pinaAnswer;

    cout << endl;
    cout << "Do you like pina coladas?\n";
    cin >> pinaAnswer;

    if (pinaAnswer == "yes")
    {
        cout << "And getting caught in the rain?\n";
        cin >> pinaAnswer;

        if (pinaAnswer == "yes")
        {
            cout << "Are you really into yoga?\n";
            cin >> pinaAnswer;

            if (pinaAnswer == "no")
            {
                cout << "Then do you have half a brain?\n";
                cin >> pinaAnswer;

                if (pinaAnswer == "yes")
                {
                    cout << "I think you're the one!\n";
                } else
                {
                    cout << "I don't think you're the one!\n";
                }
            } else
            {
                cout << "I don't think you're the one!\n";
            }
        } else
        {
            cout << "I don't think you're the one!\n";
        }
    } else
    {
        cout << "I don't think you're the one!\n";
    }

    //-----2 Buzfeed quiz-----

    int trait1,trait2,userTraitInput;
    trait1 = 5, trait2 = 5;

    cout << endl;
    cout << "Answer some questions to determine what bending element you have.\nEnter values from 1-4 to select an answer. Are you ready?\n";
    cout << "1: Yes\n2: No\n";
    cin >> userTraitInput;

    //Begin quizz
    if (userTraitInput == 1)
    {
        //Question 1
        cout << "You are trying to enter Omashu city, but the guards won't let you in! What do you do?\n";
        cout << "1: Find another way in and break into the city.\n"; //trait2 -
        cout << "2: Try to convince them you mean no harm.\n"; //trait1 +
        cout << "3: Accept and move on. You can try another day.\n"; //trait2 +
        cout << "4: Refuse to leave until they let you in.\n"; //trait1 -
        cin >> userTraitInput;

        switch (userTraitInput)
        {
            case 1: trait2 -= 1; break;
            case 2: trait1 += 1; break;
            case 3: trait2 += 1; break;
            case 4: trait1 -= 1; break;
            default: cout << "You didn't enter a valid number! Your response was discarded\n";
        }

        //Question 2
        cout << "You eventually get into Omashu city. A man selling cabbages bumps into you, spilling them everywhere.\n"
            "He apologizes and asks you for help cleaning them up, but you have somewhere to be.";
        cout << "1: Not your business, you've got places to be. Turn him down.\n"; //trait1 -
        cout << "2: Help him if you agrees to tell you of any interesting places in Omashu.\n"; //trait1 +
        cout << "3: Clean up the cabbages, it won't hurt if you're late.\n"; //trait2 +
        cout << "4: Demand compensation for making you late and getting cabbage over your clothes.\n"; //trait2 -
        cin >> userTraitInput;

        switch (userTraitInput)
        {
        case 1: trait1 -= 1; break;
        case 2: trait1 += 1; break;
        case 3: trait2 += 1; break;
        case 4: trait2 -= 1; break;
        default: cout << "You didn't enter a valid number! Your response was discarded\n";
        }

        //Question 3
        cout << "You're looking for some work and see a board of missives. Four jobs are posted.\n"
            "You'll need at least 50 coppers for a room at the inn, or you'll have to sleep outside.\n"
            "Which do you take?\n";
        cout << "1: Assisting to distribute aid to sick citizens, 20 coppers.\n"; //trait2 +
        cout << "2: Underground boxing match, 80 coppers.\n"; //trait1 -
        cout << "3: Guard duty to escort a merchant, 40 coppers, plus you keep the loot of any bandits you kill.\n"; //trait2 -
        cout << "4: Explore a newly discovered ruin as an archeological assistant, 80 coppers.\n"; //trait1 +
        cin >> userTraitInput;

        switch (userTraitInput)
        {
        case 1: trait2 += 1; break;
        case 2: trait1 -= 1; break;
        case 3: trait2 -= 1; break;
        case 4: trait1 += 1; break;
        default: cout << "You didn't enter a valid number! Your response was discarded\n";
        }

        //Question 4
        cout << "The next day, you leave Omashu and travel North. On the road, you're assailed by two bandits!\n"
            "One is injured and probably can't fight well. They say they'll let you live if you hand over your money.\n"
            "What do you do?\n";
        cout << "1: Fight back... and leave no witnesses. They might come after you later otherwise.\n"; //trait2 -
        cout << "2: Offer to treat the injured one's wounds if they will let you keep your money.\n"; //trait2 +
        cout << "3: Run away as fast as you can!\n"; //trait1 +
        cout << "4: Refuse, you can take them. Knock them out and tie them up.\n"; //trait1 -
        cin >> userTraitInput;

        switch (userTraitInput)
        {
        case 1: trait2 -= 1; break;
        case 2: trait2 += 1; break;
        case 3: trait1 += 1; break;
        case 4: trait1 -= 1; break;
        default: cout << "You didn't enter a valid number! Your response was discarded\n";
        }

        //Question 5
        cout << "You get to your friend's place in the Northern coast.\n"
            "After some rest, you prepare to board a ship to take you to the mysterious city of the Northern Water Tribe.\n"
            "But your friend suddenly needs help: She and a few others are going to overthrow the corrupt local government!\n"
            "If you help them, though, you will miss the ship, and another won't arrive for 6 months.\n";
        cout << "1: Join in, under the condition that you get a position of authority in the new government.\n"; //trait2 -
        cout << "2: Wish them luck. You can't miss the adventure of going North, and war isn't your thing.\n"; //trait1 +
        cout << "3: Stay to try and convince them violence isn't the answer, and petition for change.\n"; //trait2 +
        cout << "4: Agree to help them, you'll never turn down a friend. You can catch another ship next year.\n"; //trait1 -
        cin >> userTraitInput;

        switch (userTraitInput)
        {
        case 1: trait2 -= 1; break;
        case 2: trait1 += 1; break;
        case 3: trait2 += 1; break;
        case 4: trait1 -= 1; break;
        default: cout << "You didn't enter a valid number! Your response was discarded\n";
        }

        //Question 6
        cout << "You eventually make it to the Northern Water Tribe, but as you get off the ship, a guard stops you.\n"
            "He says non citizens aren't allowed in, and you need to register first.\n"
            "What do you do?\n";
        cout << "1: Wander around to other settlements, you're sure to find something interesting eventually.\n"; //trait1 +
        cout << "2: Head over to the port authority to register, your other tasks can wait.\n"; //trait2 +
        cout << "3: Nobody tells you what to do. Try to convince him you don't need one.\n"; //trait1 -
        cout << "4: Lie about having a personal invitation from the royal family, then sneak away once in.\n"; //trait2 -
        cin >> userTraitInput;

        switch (userTraitInput)
        {
        case 1: trait1 += 1; break;
        case 2: trait2 += 1; break;
        case 3: trait1 -= 1; break;
        case 4: trait2 -= 1; break;
        default: cout << "You didn't enter a valid number! Your response was discarded\n";
        }

        cout << "You have finished the quiz. Based on your actions, you have the following affinity:\n\n";

        //Assignment. Trait1 > 5 == air, < 5 == earth. Trait2 > 5 == water, < 5 == fire. Edge cases specialize. Trait1 && trait2 == 5, avatar.
        if (trait1 < 5)
        {
            if (trait2 < 5)
            {
                cout << "Fire bending! You are hot headed, driven, and ambitious.\n"
                    "You'll stop at nothing to obtain what you want, and eliminate all who stand in your way.\n";
            } else if (trait2 > 5)
            {
                cout << "Earth bending! You are stubborn but reliable, and there is no problem you can't settle with your fists.\n"
                    "It's your way or the highway.\n";
            } else //trait1 is < 5 while trait2 is default
            {
                cout << "Earth bending! You are stubborn but reliable, and there is no problem you can't settle with your fists.\n"
                    "It's your way or the highway.\nYour strong affinity for earth also gives you the rare ability to bend metal!\n";
            }
        } else if (trait1 > 5)
        {
            if (trait2 < 5)
            {
                cout << "Air bending! You are care free, prefer to avoid conflict, and always looking for the next adventure.\n"
                    "You go where the wind takes you.\n";
            } else if (trait2 > 5)
            {
                cout << "Water bending! You are adaptable and seek peace, but can rise to the challenge if needed.\n"
                    "Helping others and maintaining balance are what's important.\n";
            } else //trait1 is > 5 while trait2 is default
            {
                cout << "Air bending! You are care free, prefer to avoid conflict, and always looking for the next adventure.\n"
                    "You go where the wind takes you. Your strong affinity for air gives you the rare ability of true flight.\n"
                    "Like the monks of old, you need not ever touch the ground again.\n";
            }
        //Trait1 is default
        } else if (trait2 < 5)
        {
            cout << "Fire bending! You are hot headed, driven, and ambitious.\n"
                "You'll stop at nothing to obtain what you want, and eliminate all who stand in your way.\n"
                "Your strong affinity for fire gives you the rare ability of lightning bending!\n";
        } else if (trait2 > 5)
        {
            cout << "Water bending! You are adaptable and seek peace, but can rise to the challenge if needed.\n"
                "Helping others and maintaining balance are what's important.\n"
                "Your strong affinity for water gives you the rare ability of blood bending, allowing you to manipulate the bodies of others...\n"
                "A tool of great good, or terrible evil.\n";
        } else //trait 1 and 2 == default
        {
            cout << "You have a perfectly balanced affinity of all four elements. You are... the Avatar!\n";
        }


    } else if (userTraitInput == 2)
    {
        cout << "Ok, exiting the quiz.\n";
    //Incorrect entry, exit quizz.
    } else
    {
        cout << "You didn't enter a valid number! Try again when you can follow instructions.\n";
    }

    //-----3: 8 Ball-----
    random_device random;
    uniform_int_distribution randomInt(0, 7);
    int eightBall = randomInt(random);
    string eightBallAnswer;

    cout << endl;
    cout << "Ask the 8 ball a y/n question: ";
    getline(cin.ignore(), eightBallAnswer);

    switch (eightBall)
    {
        case 0: cout << "Question: " << eightBallAnswer << " It may be so\n";
        break;
        case 1: cout << "Question: " << eightBallAnswer << "\nThat is unlikely\n";
        break;
        case 2: cout << "Question: " << eightBallAnswer << "\nThat's a dumb question\n";
        break;
        case 3: cout << "Question: " << eightBallAnswer << "\nThe answer will be revealed soon\n";
        break;
        case 4: cout << "Question: " << eightBallAnswer << "\nIt will never happen\n";
        break;
        case 5: cout << "Question: " << eightBallAnswer << "\nZai shou sha?\n";
        break;
        case 6: cout << "Question: " << eightBallAnswer << "\nIt will not be\n";
        break;
        case 7: cout << "Question: " << eightBallAnswer << "\nNo\n";
        break;
        default: cout << eightBallAnswer << "\nError in random int generation\n";
    }

    //-----4: Trunks and flops-----

    string questionTrunks;
    string questionFlops;

    cout << endl;
    cout << "Are you wearing trunks?\n";
    cin >> questionTrunks;
    cout << "Are you wearing flip flops?\n";
    cin >> questionFlops;

    if ((questionTrunks == "yes") && (questionFlops == "yes"))
    {
        cout << "We drinking Santana Champ (because it is so crisp)\n";
    } else
    {
        cout << "It's a pretty lonely island...\n";
    }

    //-----5: Age ranges-----

    int age;

    cout << endl;
    cout << "What is your age?\n";
    cin >> age;

    if (age < 0)
    {
        cout << "Liar!\n";
    } else if (age > 0 && age < 12)
    {
        cout << "Ew, a child!\n";
    } else if (age > 11 && age < 18)
    {
        cout << "Teenagers scare,\nThe living shit ooout of me.\nThey couldn't care less,\nAs long as someone will bleeed...\n";
    } else if (age > 17 && age < 30)
    {
        cout << "Unc!\n";
    } else if (age > 29 && age < 50)
    {
        cout << "Gentleman, you can't fight in here, this is the war room!\n";
    } else
    {
        cout << "*Jurassic park theme begins to play*\n";
    }

    //-----6: Guess a number.-----

    int guessStore;
    random_device randomGuess;
    uniform_int_distribution randomInt2(1, 5);
    int randomStore = randomInt2(randomGuess);

    cout << endl;
    cout << "Guess a number from 1-5: ";
    cin >> guessStore;
    cout << "The number was: " << randomStore << endl;

    if (guessStore == randomStore)
    {
        cout << "You guessed it correctly!\nYou win... Nothinnnng!";
    } else
    {
        cout << "Wrong answer. Too bad, so sad.\n";
    }

    //-----7: Average of three scores.-----

    double scoreAvg, scoreOne, scoreTwo, scoreThree;

    cout << endl;
    cout << "Enter three scores on different lines: \n";
    cin >> scoreOne;
    cin >> scoreTwo;
    cin >> scoreThree;
    scoreAvg = (scoreOne + scoreTwo + scoreThree) / 3;
    cout << setprecision(3) << "Your average score is " << scoreAvg << endl;
    if (scoreAvg >= 90.0)
    {
        cout << "Your grade is A\n";
    } else if (scoreAvg >= 80.0)
    {
        cout << "Your grade is B\n";
    } else if (scoreAvg >= 60.0)
    {
        cout << "Your grade is C\n";
    } else {
        cout << "You're probably failing...\n";
    }

    //-----8: Cake question.-----

    string cakeQueston;

    cout << endl;
    cout << "Do you like chocolate cake?\n";
    cin >> cakeQueston;
    if (cakeQueston == "yes")
    {
        cout << "Me too!\n";
    } else
    {
        cout << "I think I see some on the table over there!\n";
    }

    //-----9: 9000 check-----

    int nineThouCheck;

    cout << endl;
    cout << "Enter an integer: \n";
    cin >> nineThouCheck;
    if (nineThouCheck > 9000)
    {
        cout << "It is over 9000!\n";
    }

    //-----10: If wishes were horses-----

    string wishes;
    string horses = "horses";

    cout << endl;
    cout << "Enter a wish: \n";
    cin >> wishes;

    if (wishes == horses)
    {
        cout << "Beggers will ride!\n";
    }

    //-----11: Realtor interest calculator-----

    double homeValue;

    cout << endl;
    cout << "Enter the value of the home to calculate your commission: \n";
    cin >> homeValue;

    if (homeValue < 250000)
    {
        cout << "Your commission is 4% and equal to: $" << fixed << setprecision(2) << homeValue * 0.04 << endl;
    } else if (homeValue < 500000)
    {
        cout << "Your commission is 2% and equal to: $" << fixed << setprecision(2) << homeValue * 0.02 << endl;
    } else
    {
        cout << "Your commission is 1% and equal to: $" << fixed << setprecision(2) << homeValue * 0.01 << endl;
    }

    //-----12: Time converter-----

    int days,hours,minutes,seconds,timeInput;

    cout << endl;
    cout << "Enter a value in seconds greater than 20,000: \n";
    cin >> timeInput;

    //Probably a cleaner way of doing this with more vars without repeat calculations, but I'm being lazy
    days = timeInput / 86400;
    hours = (timeInput % 86400) / 3600;
    minutes = ((timeInput % 86400) % 3600) / 60;
    seconds = ((timeInput % 86400) % 3600) % 60;

    cout << format("{} seconds is equal to {} days, {} hours, {} minutes, and {} seconds.\n", timeInput, days, hours, minutes, seconds) << endl;

    //-----13: Roman numeral converter-----

    int storeRomanNumber;

    cout << endl;
    cout << "Enter a number from 1-10 to convert it to Roman numerals: \n";
    cin >> storeRomanNumber;

    switch (storeRomanNumber)
    {
        case 1: cout << storeRomanNumber << " in Roman numerals is: I\n";
        break;
        case 2: cout << storeRomanNumber << " in Roman numerals is: II\n";
        break;
        case 3: cout << storeRomanNumber << " in Roman numerals is: III\n";
        break;
        case 4: cout << storeRomanNumber << " in Roman numerals is: IV\n";
        break;
        case 5: cout << storeRomanNumber << " in Roman numerals is: V\n";
        break;
        case 6: cout << storeRomanNumber << " in Roman numerals is: VI\n";
        break;
        case 7: cout << storeRomanNumber << " in Roman numerals is: VII\n";
        break;
        case 8: cout << storeRomanNumber << " in Roman numerals is: VIII\n";
        break;
        case 9: cout << storeRomanNumber << " in Roman numerals is: IX\n";
        break;
        case 10: cout << storeRomanNumber << " in Roman numerals is: X\n";
        break;
        default: cout << "Numerus legitimus non est, o plebeie!\n";
    }

    return 0;
}