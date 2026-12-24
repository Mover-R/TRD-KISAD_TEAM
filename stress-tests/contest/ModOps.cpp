#include "../utilities/template.h"
#include "../../content/contest/ModOps.h"

int main() {
	assert(add(mod - 1, 1) == 0);
	assert(sub(0, 0) == 0 && sub(0, 1) == mod - 1);
	assert(mul(mod - 1, mod - 1) == 1);
	assert(binpow(2, 0) == 1);
	for (int m = 2; m <= 100; ++m) {
		mod = m;
		bool prime = true;
		for (int d = 2; d * d <= m; ++d)
			if (m % d == 0) prime = false;
		for (ll a = -m; a <= m; ++a) {
			ll x, y, d = gcd(a, mod, x, y);
			assert(d == std::gcd(a, mod) && a*x + mod*y == d);
			ll inv = mod_inv(a);
			if (d == 1) assert(0 <= inv && inv < m && (a*inv%m + m)%m == 1);
			else assert(inv == -1);
			if (prime) assert(mod_inv_prime(a) == inv);
		}
	}
	cout << "Tests passed!\n";
}
