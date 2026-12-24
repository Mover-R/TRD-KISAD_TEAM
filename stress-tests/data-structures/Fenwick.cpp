#include "../utilities/template.h"

#include "../../content/data-structures/Fenwick.h"

int main() {
	rep(n,0,17) {
		Fenwick f(n);
		vector<ll> a(n);
		rep(i,0,n) {
			a[i] = (i * 3 + n) % 7;
			f.add(i, a[i]);
		}
		rep(l,0,n+1) rep(r,l,n+1)
			assert(f.sum(l, r) == accumulate(a.begin()+l, a.begin()+r, 0LL));
		partial_sum(all(a), a.begin());
		rep(x,0,7*n+2)
			assert(f.lower_bound(x) == lower_bound(all(a), x) - a.begin());
	}

	Fenwick2D f2(4, 3);
	Fenwick3D f3(4, 3, 5);
	ll a[4][3][5] = {};
	rep(i,0,100) {
		int x = rand()%4, y = rand()%3, z = rand()%5;
		ll d = (rand()%7 - 3) * (1LL << 32);
		a[x][y][z] += d;
		f2.add(x, y, d);
		f3.add(x, y, z, d);
	}
	rep(x,0,5) rep(X,x,5) rep(y,0,4) rep(Y,y,4) rep(z,0,6) rep(Z,z,6) {
		ll ans = 0;
		rep(i,x,X) rep(j,y,Y) rep(k,z,Z) ans += a[i][j][k];
		assert(f3.sum(x, y, z, X, Y, Z) == ans);
		if (z == 0 && Z == 5) assert(f2.sum(x, y, X, Y) == ans);
	}
	cout << "Tests passed!\n";
}
