#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main()
{
    double a,b,c;
    a = 1.0;
    b = 3.0;
    c = 2.0;
    
    cout << fixed << setprecision(2) << showpoint << "The solutions are "
        << ((-1 * b) + sqrt(pow(b,2) - (4 * a * c))) / (2 * a) << " and "
        << ((-1 * b) - sqrt(pow(b,2) - (4 * a * c))) / (2 * a) << endl;

    const double lightSpeed = 299792458;
    double mass = 0.0;

    cout << "Enter a mass to calculate its kinetic energy: \n";
    cin >> mass;
    cout << fixed << showpoint << setprecision(2) << mass * pow(lightSpeed,2) << endl;

    return 0;
}