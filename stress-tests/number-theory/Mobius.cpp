#include "../utilities/template.h"
#include "../../content/number-theory/Mobius.h"
#include "../../content/number-theory/phiFunction.h"

int main() {
	assert(mobius(0) == vi{0});
	assert(eulerPhi(0) == vi{0});
	const int n = 200;
	vi mu = mobius(n), phi = eulerPhi(n);
	ll pairs = 0;
	for (int x = 1; x <= n; ++x) {
		int coprime = 0, sum = 0;
		ll viaMu = 0;
		for (int d = 1; d <= x; ++d) {
			coprime += gcd(x, d) == 1;
			if (x % d == 0) sum += mu[d];
			viaMu += 1LL * mu[d] * (x / d) * (x / d);
		}
		pairs += x == 1 ? 1 : 2 * coprime;
		assert(phi[x] == coprime);
		assert(sum == (x == 1));
		assert(viaMu == pairs);
	}
	cout << "Tests passed!\n";
}
