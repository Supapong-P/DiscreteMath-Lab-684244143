// Lab 2-1: Sets, set operations and finite cardinality (C++17)
#include <iostream>
#include <set>
#include <vector>
#include <algorithm>
#include <iterator>
#include <utility>
using namespace std;
using Set = set<int>;

Set unite(const Set& a, const Set& b) {
    Set r; set_union(a.begin(), a.end(), b.begin(), b.end(), inserter(r,r.end())); return r;
}
Set intersect(const Set& a, const Set& b) {
    Set r; set_intersection(a.begin(), a.end(), b.begin(), b.end(), inserter(r,r.end())); return r;
}
Set difference(const Set& a, const Set& b) {
    Set r; set_difference(a.begin(), a.end(), b.begin(), b.end(), inserter(r,r.end())); return r;
}
Set complement(const Set& a, const Set& universe) { return difference(universe,a); }
bool subset(const Set& a, const Set& b) { return includes(b.begin(),b.end(),a.begin(),a.end()); }
void printSet(const Set& a) {
    cout << '{'; bool first=true;
    for(int x:a) { if(!first) cout << ", "; cout << x; first=false; }
    cout << '}';
}
void show(const char* name,const Set& a) { cout << name << " = "; printSet(a); cout << '\n'; }
int failures=0;
void check(const char* law,bool result) { cout << law << ": " << (result?"PASS":"FAIL") << '\n'; if(!result) ++failures; }
// Construct all subsets by choosing whether to include each element.
vector<Set> powerSet(const Set& a) {
    vector<Set> result(1); // Start with the empty subset.
    for(int x:a) {
        size_t n=result.size();
        for(size_t i=0;i<n;++i) { Set next=result[i]; next.insert(x); result.push_back(next); }
    }
    return result;
}
int main() {
    const Set U{1,2,3,4,5,6}, A{1,2,3}, B{3,4,5}, C{2,4,6}, E{};
    cout << "1. Basic sets\n"; show("U",U); show("A",A); show("B",B); show("C",C);
    cout << boolalpha << "2 belongs to A: " << (A.count(2)!=0) << '\n';
    check("Empty set is a subset of A",subset(E,A));
    check("A is a proper subset of U",subset(A,U)&&A!=U);
    check("Order and duplicates do not affect equality", A==Set{3,2,1,1});
    cout << "\n2. Set operations\n";
    show("A union B",unite(A,B)); show("A intersection B",intersect(A,B));
    show("A - B",difference(A,B)); show("Complement of A",complement(A,U));
    show("Symmetric difference",unite(difference(A,B),difference(B,A)));
    cout << "\n3. Set identities (example checks)\n";
    check("Identity union",unite(A,E)==A); check("Identity intersection",intersect(A,U)==A);
    check("Domination union",unite(A,U)==U); check("Domination intersection",intersect(A,E)==E);
    check("Idempotent union",unite(A,A)==A); check("Idempotent intersection",intersect(A,A)==A);
    check("Double complement",complement(complement(A,U),U)==A);
    check("Commutative union",unite(A,B)==unite(B,A)); check("Commutative intersection",intersect(A,B)==intersect(B,A));
    check("Associative union",unite(unite(A,B),C)==unite(A,unite(B,C)));
    check("Associative intersection",intersect(intersect(A,B),C)==intersect(A,intersect(B,C)));
    check("Distributive union",unite(A,intersect(B,C))==intersect(unite(A,B),unite(A,C)));
    check("Distributive intersection",intersect(A,unite(B,C))==unite(intersect(A,B),intersect(A,C)));
    check("De Morgan union",complement(unite(A,B),U)==intersect(complement(A,U),complement(B,U)));
    check("De Morgan intersection",complement(intersect(A,B),U)==unite(complement(A,U),complement(B,U)));
    check("Absorption union",unite(A,intersect(A,B))==A); check("Absorption intersection",intersect(A,unite(A,B))==A);
    check("Complement union",unite(A,complement(A,U))==U); check("Complement intersection",intersect(A,complement(A,U))==E);
    check("Difference identity",difference(A,B)==intersect(A,complement(B,U)));
    cout << "\n4. Power set and Cartesian product\nP(A) = { ";
    auto subsets=powerSet(A); for(const auto& s:subsets) {printSet(s); cout << ' ';} cout << "}\n";
    vector<pair<int,int>> product;
    for(int a:A) for(int b:B) product.emplace_back(a,b);
    cout << "A x B = "; for(auto [a,b]:product) cout << '(' << a << ',' << b << ") "; cout << '\n';
    cout << "\n5. Cardinality\n|A| = " << A.size() << ", |P(A)| = " << subsets.size() << ", |A x B| = " << product.size() << '\n';
    check("Power set cardinality",subsets.size()==(1u<<A.size()));
    check("Product cardinality",product.size()==A.size()*B.size());
    check("Inclusion-exclusion",unite(A,B).size()+intersect(A,B).size()==A.size()+B.size());
    // A finite example of a bijection between equally sized sets.
    auto j=B.begin(); cout << "Bijection A -> B: "; for(int a:A) cout << a << "->" << *j++ << ' '; cout << '\n';
    cout << "Failures: " << failures << '\n'; return failures!=0;
}
