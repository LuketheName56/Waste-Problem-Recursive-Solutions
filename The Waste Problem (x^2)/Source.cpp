#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

// function prototypes
long double f(long double n);
long double bisectionMethod(long double a, long double b);
void PopulateSolutionsArray(long double a, long double b);

// global variables
const int MAX = 1000;
long double solutions[MAX];
long double totalCounter = 0;
int x = 0;

int main() {

    cout << "This program shows the first 1000 solutions to the waste equation obtained recursively. " << endl;
    cout << "For more information, see page 9 in 'The Waste Problem' document. " << endl << endl;
    cout << "Press Enter to continue..." << endl << endl;
    std::cin.get(); // Waits for the user to press Enter

    solutions[0] = 1;
    totalCounter = solutions[0];
    // Interval [a, b]
    long double a = 0.0, b = 1.0;
    PopulateSolutionsArray(a, b);

    for (int i = 0; i < MAX; i++) {
        cout << "solution " << i << ":  " << solutions[i] << fixed
            << setprecision(15) << endl;
    }
    cout << endl << endl << "End of output. " << endl;
    cout << "Press Enter to quit the program..." << endl << endl;
    std::cin.get(); // Waits for the user to press Enter

}

// Function f(n) = (2 * (current n ^3)) + (3 * (sum of all previous solutions)) - 2
long double f(long double n) {
    return (2 * pow(n, 3)) + (3 * totalCounter * pow(n, 2)) - 2;
}

// Bisection method to find the root
long double bisectionMethod(long double a, long double b) {
    long double tolerance = 1e-30;
    long int maxIterations = 1000;

    //if *both* are positive or negative, condition is false
    if (f(a) * f(b) >= 0) {
        cout << "Error: The function must have opposite signs at a and b." << endl;
        return -1; // Return an error code
    }

    long double midpoint = a;
    long int iterations = 0;

    while (((b - a) / 2.0 > tolerance) && (iterations < maxIterations)) {
        midpoint = (a + b) / 2.0;

        if (f(midpoint) == 0.0) {
            break; // Exact root found
        }
        else if (f(a) * f(midpoint) < 0) {
            b = midpoint; // Root lies between a and midpoint
        }
        else {
            a = midpoint; // Root lies between midpoint and b
        }

        iterations++;
    }

    return midpoint; // Return the approximate root
}

void PopulateSolutionsArray(long double a, long double b) {
    // solutions[0] is already set to 1
    for (int i = 1; i < MAX; i++) {
        // a = solutions[i];
        solutions[i] = bisectionMethod(a, b);
        totalCounter += solutions[i];
    }
}