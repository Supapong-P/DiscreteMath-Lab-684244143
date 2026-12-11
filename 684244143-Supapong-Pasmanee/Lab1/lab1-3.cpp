// Lab 1-3 - Activity 4: Logical equivalences
// Reference: Rosen, Discrete Mathematics and Its Applications, 8th ed., Ch. 1.3
// Build: g++ -std=c++17 -Wall -Wextra lab1-3.cpp -o lab1-3

#include <functional>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

// Exhaustively compare two Boolean expressions over n variables.
bool verify(const string& title,
            const string& math,
            const string& cpp,
            int n,
            const function<bool(const vector<bool>&)>& lhs,
            const function<bool(const vector<bool>&)>& rhs) {
    cout << title << '\n';
    cout << "  Math: " << math << '\n';
    cout << "  C++ : " << cpp << '\n';

    for (int i = 0; i < n; ++i) cout << setw(7) << char('p' + i);
    cout << setw(7) << "LHS" << setw(7) << "RHS" << setw(9) << "Equal" << '\n';

    bool all = true;

    // Descending masks produce the required T-first row order.
    for (int mask = (1 << n) - 1; mask >= 0; --mask) {
        vector<bool> v(n);
        for (int i = 0; i < n; ++i)
            v[i] = ((mask >> (n - 1 - i)) & 1) != 0;

        bool left = lhs(v);
        bool right = rhs(v);

        for (int i = 0; i < n; ++i) cout << setw(7) << tf(v[i]);
        cout << setw(7) << tf(left)
             << setw(7) << tf(right)
             << setw(9) << (left == right ? "yes" : "NO") << '\n';

        all = all && (left == right);
    }

    cout << "  Equivalent: " << (all ? "YES" : "NO") << "\n\n";
    return all;
}

int main() {
    cout << "Activity 4 - Logical equivalences (exhaustive checks)\n\n";

    bool ok = true;

    ok = verify("Identity (AND)", "p AND T = p", "p && true == p", 1,
                [](const vector<bool>& v) { return v[0] && true; },
                [](const vector<bool>& v) { return v[0]; }) && ok;

    ok = verify("Identity (OR)", "p OR F = p", "p || false == p", 1,
                [](const vector<bool>& v) { return v[0] || false; },
                [](const vector<bool>& v) { return v[0]; }) && ok;

    ok = verify("Domination (OR)", "p OR T = T", "p || true == true", 1,
                [](const vector<bool>& v) { return v[0] || true; },
                [](const vector<bool>&) { return true; }) && ok;

    ok = verify("Domination (AND)", "p AND F = F", "p && false == false", 1,
                [](const vector<bool>& v) { return v[0] && false; },
                [](const vector<bool>&) { return false; }) && ok;

    ok = verify("Idempotent (AND)", "p AND p = p", "p && p == p", 1,
                [](const vector<bool>& v) { return v[0] && v[0]; },
                [](const vector<bool>& v) { return v[0]; }) && ok;

    ok = verify("Idempotent (OR)", "p OR p = p", "p || p == p", 1,
                [](const vector<bool>& v) { return v[0] || v[0]; },
                [](const vector<bool>& v) { return v[0]; }) && ok;

    ok = verify("Double negation", "NOT NOT p = p", "!!p == p", 1,
                [](const vector<bool>& v) { return !(!v[0]); },
                [](const vector<bool>& v) { return v[0]; }) && ok;

    ok = verify("Commutative (AND)", "p AND q = q AND p", "p && q == q && p", 2,
                [](const vector<bool>& v) { return v[0] && v[1]; },
                [](const vector<bool>& v) { return v[1] && v[0]; }) && ok;

    ok = verify("Commutative (OR)", "p OR q = q OR p", "p || q == q || p", 2,
                [](const vector<bool>& v) { return v[0] || v[1]; },
                [](const vector<bool>& v) { return v[1] || v[0]; }) && ok;

    ok = verify("Associative (AND)", "(p AND q) AND r = p AND (q AND r)",
                "(p && q) && r == p && (q && r)", 3,
                [](const vector<bool>& v) { return (v[0] && v[1]) && v[2]; },
                [](const vector<bool>& v) { return v[0] && (v[1] && v[2]); }) && ok;

    ok = verify("Associative (OR)", "(p OR q) OR r = p OR (q OR r)",
                "(p || q) || r == p || (q || r)", 3,
                [](const vector<bool>& v) { return (v[0] || v[1]) || v[2]; },
                [](const vector<bool>& v) { return v[0] || (v[1] || v[2]); }) && ok;

    ok = verify("Distributive (AND over OR)",
                "p AND (q OR r) = (p AND q) OR (p AND r)",
                "p && (q || r) == (p && q) || (p && r)", 3,
                [](const vector<bool>& v) { return v[0] && (v[1] || v[2]); },
                [](const vector<bool>& v) { return (v[0] && v[1]) || (v[0] && v[2]); }) && ok;

    ok = verify("Distributive (OR over AND)",
                "p OR (q AND r) = (p OR q) AND (p OR r)",
                "p || (q && r) == (p || q) && (p || r)", 3,
                [](const vector<bool>& v) { return v[0] || (v[1] && v[2]); },
                [](const vector<bool>& v) { return (v[0] || v[1]) && (v[0] || v[2]); }) && ok;

    ok = verify("De Morgan (AND)", "NOT (p AND q) = NOT p OR NOT q",
                "!(p && q) == !p || !q", 2,
                [](const vector<bool>& v) { return !(v[0] && v[1]); },
                [](const vector<bool>& v) { return !v[0] || !v[1]; }) && ok;

    ok = verify("De Morgan (OR)", "NOT (p OR q) = NOT p AND NOT q",
                "!(p || q) == !p && !q", 2,
                [](const vector<bool>& v) { return !(v[0] || v[1]); },
                [](const vector<bool>& v) { return !v[0] && !v[1]; }) && ok;

    ok = verify("Absorption (OR)", "p OR (p AND q) = p",
                "p || (p && q) == p", 2,
                [](const vector<bool>& v) { return v[0] || (v[0] && v[1]); },
                [](const vector<bool>& v) { return v[0]; }) && ok;

    ok = verify("Absorption (AND)", "p AND (p OR q) = p",
                "p && (p || q) == p", 2,
                [](const vector<bool>& v) { return v[0] && (v[0] || v[1]); },
                [](const vector<bool>& v) { return v[0]; }) && ok;

    ok = verify("Negation (OR)", "p OR NOT p = T", "p || !p == true", 1,
                [](const vector<bool>& v) { return v[0] || !v[0]; },
                [](const vector<bool>&) { return true; }) && ok;

    ok = verify("Negation (AND)", "p AND NOT p = F", "p && !p == false", 1,
                [](const vector<bool>& v) { return v[0] && !v[0]; },
                [](const vector<bool>&) { return false; }) && ok;

    ok = verify("Implication", "p -> q = NOT p OR q",
                "implies(p, q) == (!p || q)", 2,
                [](const vector<bool>& v) { return implies(v[0], v[1]); },
                [](const vector<bool>& v) { return !v[0] || v[1]; }) && ok;

    ok = verify("Negated implication", "NOT (p -> q) = p AND NOT q",
                "!implies(p, q) == (p && !q)", 2,
                [](const vector<bool>& v) { return !implies(v[0], v[1]); },
                [](const vector<bool>& v) { return v[0] && !v[1]; }) && ok;

    ok = verify("Contraposition", "p -> q = NOT q -> NOT p",
                "implies(p, q) == implies(!q, !p)", 2,
                [](const vector<bool>& v) { return implies(v[0], v[1]); },
                [](const vector<bool>& v) { return implies(!v[1], !v[0]); }) && ok;

    ok = verify("Biconditional (via implications)",
                "p <-> q = (p -> q) AND (q -> p)",
                "p == q == implies(p,q) && implies(q,p)", 2,
                [](const vector<bool>& v) { return v[0] == v[1]; },
                [](const vector<bool>& v) {
                    return implies(v[0], v[1]) && implies(v[1], v[0]);
                }) && ok;

    ok = verify("Biconditional (via AND/OR)",
                "p <-> q = (p AND q) OR (NOT p AND NOT q)",
                "p == q == (p && q) || (!p && !q)", 2,
                [](const vector<bool>& v) { return v[0] == v[1]; },
                [](const vector<bool>& v) {
                    return (v[0] && v[1]) || (!v[0] && !v[1]);
                }) && ok;

    ok = verify("XOR (via OR/NAND)", "p XOR q = (p OR q) AND NOT (p AND q)",
                "p != q == (p || q) && !(p && q)", 2,
                [](const vector<bool>& v) { return v[0] != v[1]; },
                [](const vector<bool>& v) {
                    return (v[0] || v[1]) && !(v[0] && v[1]);
                }) && ok;

    ok = verify("XOR (via NOT biconditional)", "p XOR q = NOT (p <-> q)",
                "p != q == !(p == q)", 2,
                [](const vector<bool>& v) { return v[0] != v[1]; },
                [](const vector<bool>& v) { return !(v[0] == v[1]); }) && ok;

    cout << "All equivalences verified: " << (ok ? "YES" : "NO") << '\n';
    return ok ? 0 : 1;
}
