// Lab 1-2 - Activity 3: Compound propositions
// Reference: Rosen, Discrete Mathematics and Its Applications, 8th ed., Ch. 1.1
// Build: g++ -std=c++17 -Wall -Wextra lab1-2.cpp -o lab1-2

#include <iostream>
#include <initializer_list>
using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

const char* classify(bool anyTrue, bool anyFalse) {
    if (anyTrue && !anyFalse) return "TAUTOLOGY";
    if (!anyTrue && anyFalse) return "CONTRADICTION";
    return "CONTINGENCY";
}

int main() {
    bool anyTrueFirst = false, anyFalseFirst = false;
    bool anyTrueThird = false, anyFalseThird = false;

    cout << "p q r | p AND q | NOT r | (p AND q) OR NOT r | NOT (p OR q) | (p AND q)->r\n";

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool first = (p && q) || !r;
                bool second = !(p || q);
                bool third = implies(p && q, r);

                if (first) anyTrueFirst = true; else anyFalseFirst = true;
                if (third) anyTrueThird = true; else anyFalseThird = true;

                cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " | "
                     << tf(p && q) << " | " << tf(!r) << " | "
                     << tf(first) << " | " << tf(second) << " | "
                     << tf(third) << '\n';
            }
        }
    }

    cout << "\nClassification:\n";
    cout << "  (p AND q) OR NOT r is a "
         << classify(anyTrueFirst, anyFalseFirst) << ".\n";
    cout << "  (p AND q) -> r is a "
         << classify(anyTrueThird, anyFalseThird) << ".\n";

    return 0;
}
