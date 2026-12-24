#include "../utilities/template.h"

#include "../../content/data-structures/SqrtDecomposition.h"
#include "../../content/data-structures/MoArray.h"

int main() {
	rep(n,0,45) {
		vector<ll> a(n);
		for (ll& x : a) x = rand()%13 - 6;
		Sqrt s(a);
		Mo m(vi(all(a)));
		vector<Mo::Query> q;
		vi expected;
		rep(l,0,n+1) rep(r,l,n+1) {
			q.push_back({l, r, sz(q)});
			expected.push_back(sz(set<ll>(a.begin()+l, a.begin()+r)));
			assert(s.sum(l, r) == accumulate(a.begin()+l, a.begin()+r, 0LL));
		}
		shuffle(all(q), mt19937(1));
		assert(m.solve(q) == expected);
		assert(m.solve({}).empty());
		assert(m.solve({{n,n,0},{0,n,1}}) == vi({0, sz(set<ll>(all(a)))}));

		if (n == 0) continue;
		rep(it,0,100) {
			int i = rand()%n;
			a[i] = (rand()%23 - 11)*(1LL << 33);
			s.update(i, a[i]);
			int l = rand()%(n+1), r = rand()%(n+1);
			if (l > r) swap(l, r);
			assert(s.sum(l, r) == accumulate(a.begin()+l, a.begin()+r, 0LL));
		}
	}
	cout << "Tests passed!\n";
}
