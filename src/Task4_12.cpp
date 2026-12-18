#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Enter count of numbers: ";
    cin >> n;

    if (n <= 0) {
        cout << "Error: count must be positive." << endl;
        return 1;
    }

    vector<int> numbers(n);
    cout << "Enter the numbers: ";
    for (int i = 0; i < n; i++) {
        cin >> numbers[i];
    }

    cout << endl;
    int steps1 = 0;
    int result1 = 0;
    for (int i = 0; i < n; i++) {
        int x = result1;
        int y = numbers[i];
        if (x < 0) x = -x;
        if (y < 0) y = -y;
        while (y != 0) {
            int r = x % y;
            steps1++;
            x = y;
            y = r;
        }
        result1 = x;
    }

    int smallest = 0;
    for (int i = 0; i < n; i++) {
        int value = numbers[i];
        if (value < 0) value = -value;
        if (value != 0 && (smallest == 0 || value < smallest)) {
            smallest = value;
        }
    }

    int steps2 = 0;
    int result2 = 0;
    for (int d = smallest; d >= 1; d--) {
        steps2++;
        bool dividesAll = true;
        for (int i = 0; i < n; i++) {
            if (numbers[i] % d != 0) {
                dividesAll = false;
                break;
            }
        }
        if (dividesAll) {
            result2 = d;
            break;
        }
    }

    cout << "Method 1 (Euclid): GCD = " << result1 << ", steps = " << steps1 << endl;
    cout << "Method 2 (try divisors): GCD = " << result2 << ", steps = " << steps2 << endl;

    if (result1 == result2) {
        cout << "Both methods give the same result." << endl;
    } else {
        cout << "The methods give different results." << endl;
    }

    if (steps1 < steps2) {
        cout << "Method 1 used fewer steps." << endl;
    } else if (steps2 < steps1) {
        cout << "Method 2 used fewer steps." << endl;
    } else {
        cout << "Both methods used the same number of steps." << endl;
    }

    return 0;
}
