// Lab 2-2: Functions, sequences, summations and matrices (C++17)
#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <stdexcept>
#include <cmath>
using namespace std;
int failures=0;
void check(const char* name,bool ok) { cout << name << ": " << (ok?"PASS":"FAIL") << '\n'; if(!ok) ++failures; }
using Mapping=map<int,int>;
using Set=set<int>;
// A map represents at most one output per input; validate totality and codomain.
bool valid(const Mapping& f,const Set& domain,const Set& codomain) {
    if(f.size()!=domain.size()) return false;
    for(int x:domain) if(!f.count(x)||!codomain.count(f.at(x))) return false;
    return true;
}
Set rangeOf(const Mapping& f) { Set r; for(auto [x,y]:f) r.insert(y); return r; }
bool injective(const Mapping& f) { return rangeOf(f).size()==f.size(); }
bool surjective(const Mapping& f,const Set& codomain) { return rangeOf(f)==codomain; }
Mapping inverse(const Mapping& f) {
    if(!injective(f)) throw invalid_argument("Inverse requires injectivity");
    Mapping r; for(auto [x,y]:f) r[y]=x; return r;
}
Mapping compose(const Mapping& g,const Mapping& f) {
    Mapping r; for(auto [x,y]:f) r[x]=g.at(y); return r;
}
void showMap(const Mapping& f) { for(auto [x,y]:f) cout << x << "->" << y << ' '; cout << '\n'; }
using Matrix=vector<vector<int>>;
// These routines assume nonempty rectangular matrices; validate dimensions first.
size_t cols(const Matrix& a) {
    if(a.empty()||a[0].empty()) throw invalid_argument("Empty matrix");
    for(const auto& row:a) if(row.size()!=a[0].size()) throw invalid_argument("Ragged matrix");
    return a[0].size();
}
Matrix add(const Matrix& a,const Matrix& b) {
    size_t n=cols(a), m=cols(b); if(a.size()!=b.size()||n!=m) throw invalid_argument("Addition dimensions");
    Matrix r=a; for(size_t i=0;i<a.size();++i) for(size_t j=0;j<n;++j) r[i][j]+=b[i][j]; return r;
}
Matrix multiply(const Matrix& a,const Matrix& b) {
    size_t n=cols(a), m=cols(b); if(n!=b.size()) throw invalid_argument("Multiplication dimensions");
    Matrix r(a.size(),vector<int>(m,0));
    for(size_t i=0;i<a.size();++i) for(size_t j=0;j<m;++j) for(size_t k=0;k<n;++k) r[i][j]+=a[i][k]*b[k][j];
    return r;
}
Matrix transpose(const Matrix& a) {
    size_t n=cols(a); Matrix r(n,vector<int>(a.size()));
    for(size_t i=0;i<a.size();++i) for(size_t j=0;j<n;++j) r[j][i]=a[i][j];
    return r;
}
Matrix booleanProduct(const Matrix& a,const Matrix& b) {
    size_t n=cols(a),m=cols(b); if(n!=b.size()) throw invalid_argument("Boolean product dimensions");
    for(const auto* matrix:{&a,&b}) for(const auto& row:*matrix) for(int x:row) if(x!=0&&x!=1) throw invalid_argument("Not a zero-one matrix");
    Matrix r(a.size(),vector<int>(m));
    for(size_t i=0;i<a.size();++i) for(size_t j=0;j<m;++j) for(size_t k=0;k<n;++k) r[i][j]=r[i][j]||(a[i][k]&&b[k][j]);
    return r;
}
void show(const Matrix& a) { for(const auto& row:a) { for(int x:row) cout << x << ' '; cout << '\n'; } }
int main() {
    cout << "1. Functions\n";
    Set D{1,2,3}, K{2,4,6}; Mapping f{{1,2},{2,4},{3,6}}, g{{2,10},{4,20},{6,30}};
    showMap(f); check("Valid total function",valid(f,D,K)); check("Injective",injective(f)); check("Surjective",surjective(f,K));
    check("Bijective",injective(f)&&surjective(f,K));
    check("Not injective",!injective(Mapping{{1,2},{2,2},{3,4}}));
    check("Not surjective onto larger codomain",!surjective(f,Set{2,4,6,8}));
    cout << "Inverse: "; showMap(inverse(f)); cout << "g composed with f: "; showMap(compose(g,f));
    check("Inverse composition",compose(inverse(f),f)==Mapping{{1,1},{2,2},{3,3}});
    cout << "floor(-2.3) = " << floor(-2.3) << ", ceil(-2.3) = " << ceil(-2.3) << '\n';
    cout << "\n2. Sequences (indices 0 through 5)\n";
    long long geometric=1, fib=0,nextFib=1;
    for(int n=0;n<6;++n) {
        cout << "n=" << n << ": arithmetic=" << 2+3*n << ", geometric=" << geometric << ", Fibonacci=" << fib << '\n';
        geometric*=2; long long temp=fib+nextFib; fib=nextFib; nextFib=temp;
    }
    cout << "\n3. Summations (n=5)\n";
    const long long n=5; long long sum=0,squares=0,cubes=0,powers=0,power=1,linear=0;
    for(long long k=1;k<=n;++k) { sum+=k; squares+=k*k; cubes+=k*k*k; linear+=2*k+3; }
    for(int k=0;k<n;++k) { powers+=power; power*=2; }
    cout << "Sum=" << sum << ", squares=" << squares << ", cubes=" << cubes << ", geometric=" << powers << '\n';
    check("Arithmetic sum",sum==n*(n+1)/2); check("Square sum",squares==n*(n+1)*(2*n+1)/6);
    check("Cube sum",cubes==sum*sum); check("Geometric sum",powers==power-1); check("Linearity",linear==2*sum+3*n);
    cout << "\n4. Matrices\n";
    Matrix A{{1,2},{3,4}}, B{{2,0},{1,2}}, C{{0,1},{1,0}}, I{{1,0},{0,1}}, Z{{0,0},{0,0}};
    cout << "A+B:\n"; show(add(A,B)); cout << "AB:\n"; show(multiply(A,B)); cout << "BA:\n"; show(multiply(B,A));
    cout << "Transpose of A:\n"; show(transpose(A));
    check("Addition commutative",add(A,B)==add(B,A)); check("Addition associative",add(add(A,B),C)==add(A,add(B,C)));
    check("Addition identity",add(A,Z)==A); check("Multiplication identity",multiply(A,I)==A&&multiply(I,A)==A);
    check("Multiplication associative",multiply(multiply(A,B),C)==multiply(A,multiply(B,C)));
    check("Left distributive",multiply(A,add(B,C))==add(multiply(A,B),multiply(A,C)));
    check("Right distributive",multiply(add(A,B),C)==add(multiply(A,C),multiply(B,C)));
    check("Multiplication not generally commutative",multiply(A,B)!=multiply(B,A));
    check("Double transpose",transpose(transpose(A))==A); check("Transpose of product",transpose(multiply(A,B))==multiply(transpose(B),transpose(A)));
    Matrix P{{1,0},{1,1}}, Q{{0,1},{1,1}};
    cout << "Boolean product:\n"; show(booleanProduct(P,Q)); check("Boolean product",booleanProduct(P,Q)==Matrix{{0,1},{1,1}});
    cout << "Failures: " << failures << '\n'; return failures!=0;
}
