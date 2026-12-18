#include <iostream>
using namespace std;

int main() {
    int a, b;
    cout << "Enter first integer a: ";
    cin >> a;
    cout << "Enter second integer b: ";
    cin >> b;

    cout << endl;
    int oldR = a;
    int r = b;
    if (oldR < 0) oldR = -oldR;
    if (r < 0) r = -r;

    int oldS = 1;
    int s = 0;
    int oldT = 0;
    int t = 1;

    cout << "Division steps:" << endl;
    if (r == 0) {
        cout << "No division steps needed." << endl;
    }

    while (r != 0) {
        int q = oldR / r;
        int remainder = oldR - q * r;
        cout << oldR << " = " << q << " * " << r << " + " << remainder << endl;

        int tempR = oldR - q * r;
        oldR = r;
        r = tempR;

        int tempS = oldS - q * s;
        oldS = s;
        s = tempS;

        int tempT = oldT - q * t;
        oldT = t;
        t = tempT;
    }

    int gcdValue = oldR;
    int x = oldS;
    int y = oldT;

    if (a < 0) x = -x;
    if (b < 0) y = -y;
    if (a == 0 && b == 0) {
        x = 0;
        y = 0;
    }

    cout << "GCD = " << gcdValue << endl;
    cout << "x = " << x << ", y = " << y << endl;
    cout << "Check: " << a << " * " << x << " + " << b << " * " << y
         << " = " << a * x + b * y << endl;

    if (a * x + b * y == gcdValue) {
        cout << "Verified: a * x + b * y = GCD" << endl;
    } else {
        cout << "Verification failed." << endl;
    }

    return 0;
}
