
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long iterations = 200'000'000LL;
    const double param1 = 4.0;
    const double param2 = 1.0;

    auto t0 = chrono::high_resolution_clock::now();

    double result = 1.0;
    for (long long i = 1; i <= iterations; ++i) {
        double base = i * param1;
        result += (1.0 / (base + param2)) - (1.0 / (base - param2));
    }
    result *= 4.0;

    auto t1 = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = t1 - t0;

    cout.setf(ios::fixed);
    cout << setprecision(12) << "Result: " << result << "\n";
    cout << setprecision(6)  << "Execution Time: " << elapsed.count() << " seconds\n";
    return 0;
}
