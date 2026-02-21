#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

std::mt19937 rnd(std::chrono::high_resolution_clock::now().time_since_epoch().count());

void solve() {}

int main() {
	ios::sync_with_stdio(0);
    cin.tie(nullptr); cout.tie(0);
    //for (int i = 2; i<MAXN; i++) lg[i] = lg[i/2] + 1;
    //pw[0] = 1; for (int i = 1; i<MAXN; i++) pw[i] = mul(pw[i - 1], p);
    ifstream inputFile("input.txt"); cin.rdbuf(inputFile.rdbuf());
    ofstream outputFile("output3wa.txt");cout.rdbuf(outputFile.rdbuf());
}