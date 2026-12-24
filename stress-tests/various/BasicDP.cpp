#include "../utilities/template.h"
#include "../../content/various/CutRod.h"
#include "../../content/various/SubsetDP.h"
#include "../../content/various/DivideAndConquerDP.h"

int main() {
	assert(cutCost(8, {}) == 0);
	assert(cutCost(10, {7, 4, 5}) == 19);
	assert(cutCost(2000000000, {1, 1000000000}) == 3000000000LL);
	assert(minPartition({0}) == 0);
	assert(minPartition({0, 5, 4, 11}) == 9);
	assert(minPartition({0, 5, 4, 3}) == 3);
	mt19937 gen(43);
	rep(n,0,9) rep(it,0,30) {
		vector<ll> a(1 << n);
		for (ll& x : a) x = int(gen()%100) - 50;
		vector<ll> b = subsetSums(a);
		rep(mask,0,1<<n) {
			ll sum = 0;
			rep(t,0,1<<n) if ((t & mask) == t) sum += a[t];
			assert(b[mask] == sum);
		}
	}

	DP d;
	d.f = [](int i, int k) { return 1LL*k*k + 1LL*(i-k)*(i-k); };
	d.solve(1, 200);
	rep(i,1,200) {
		int k = i / 2;
		assert(d.res[i] == make_pair(k, d.f(i, k)));
	}
	d.f = [](int i, int k) { return 4000000000LL + i - k; };
	d.solve(1, 10);
	assert(d.res[9] == make_pair(8, 4000000001LL));
	cout << "Tests passed!\n";
}
