#include "../utilities/template.h"

#include "../../content/data-structures/LazySegmentTree.h"

static unsigned R;
int ra() {
	R *= 791231;
	R += 1231;
	return (int)(R >> 1);
}

int main() {
	LazySegTree zero(4);
	assert(zero.query(0, 4) == 0);
	zero.set(0, 4, -(1LL << 33));
	zero.add(0, 2, 11);
	assert(zero.query(0, 1) == -(1LL << 33) + 11);
	assert(zero.query(2, 2) == LLONG_MIN);
	int N = 10;
	vector<ll> v(N);
	iota(all(v), 0);
	shuffle(all(v), mt19937(1));
	LazySegTree tr(v);
	rep(i,0,N+1) rep(j,0,N+1) if (i <= j) {
		ll ma = LLONG_MIN;
		rep(k,i,j) ma = max(ma, v[k]);
		assert(ma == tr.query(i,j));
	}
	rep(it,0,1000000) {
		int i = ra() % (N+1), j = ra() % (N+1);
		if (i > j) swap(i, j);
		int x = (ra() % 10) - 5;

		int r = ra() % 100;
		if (r < 30) {
			ll ma = LLONG_MIN;
			rep(k,i,j) ma = max(ma, v[k]);
			assert(ma == tr.query(i,j));
		}
		else if (r < 70) {
			tr.add(i, j, x);
			rep(k,i,j) v[k] += x;
		}
		else {
			tr.set(i, j, x);
			rep(k,i,j) v[k] = x;
		}
	}
	cout<<"Tests passed!"<<endl;
}
