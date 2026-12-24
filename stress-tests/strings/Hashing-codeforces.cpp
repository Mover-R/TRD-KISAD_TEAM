#include "../utilities/template.h"
#include "../../content/strings/Hashing-codeforces.h"

int main() {
	const ll base = 911382323;
	mt19937 gen(37);
	rep(it,0,10000) {
		int n = gen() % 10, alpha = gen() % 10 + 1;
		string s;
		rep(i,0,n) s += char('a' + gen() % alpha);
		StringHash h(s, base);
		set<string> strs;
		set<ll> hashes;
		rep(l,0,n+1) {
			ll expected = 0;
			rep(r,l,n+1) {
				string sub = s.substr(l, r-l);
				assert(h.get(l, r) == expected);
				assert(StringHash(sub, base).get(0, r-l) == expected);
				hashes.insert(h.get(l, r));
				strs.insert(sub);
				if (r < n) expected = (expected * base + s[r] + 1) % mod;
			}
		}
		assert(strs.size() == hashes.size());
	}
	StringHash bytes(string("\0\xff", 2));
	assert(bytes.get(0, 1) == 1 && bytes.get(1, 2) == 256);
	cout << "Tests passed!\n";
}
