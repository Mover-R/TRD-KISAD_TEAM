/**
 * Author: Simon Lindholm
 * Date: 2015-03-15
 * License: CC0
 * Source: own work
 * Description: Various self-explanatory methods for string hashing.
 * Use on Codeforces, which lacks 64-bit support and where solutions can be hacked.
 * Status: stress-tested
 */
#pragma once

int mod = 1e9 + 7;
int MAXN = 1e5;
vector<int> pw(MAXN);
int p = 29;
int add(int a, int b)  {
    if (a + b > mod) {
        return a + b - mod;
    }
    return a + b;
}
int sub(int a, int b) {
    if (a - b > 0) {
        return a - b;
    }
    return (a - b + mod);
}
int mul(int a, int b) {
    if (a * b < mod) {
        return a * b;
    }
    return (a * b + mod) % mod;
}
int mod_inverse(int a, int m = mod) {
	int m0 = m, y = 0, x = 1;
	if (m == 1) return 0;
	while (a > 1) {
		int q = a / m;
		int t = m;
		m = a % m;
		a = t;
		t = y;
		y = x - q * y;
		x = t;
	}
	if (x < 0) x += m0;
	return x;
}
int binpow(int a, int p) {
    if (p == 0) {
        return 1;
    }
    if (p % 2) {
        return mul(a, binpow(a, p - 1));
    } else {
        int b = binpow(a, p/2)%mod;
        return mul(b, b);
    }
}
int dv(int a, int b) {
    return mul(a, binpow(b, mod - 2));
}
vector<int> make_hash(string s) {
    vector<int> hash(s.size());
    hash[0] = ll(s[0] - 'a' + 1);
    for (int i = 1; i<s.size(); i++) {
        hash[i] = add(hash[i - 1], mul(ll(s[i] - 'a' + 1), pw[i]));
    }
    return hash;
}
int get_hash(int l, int r, vector<int> &hash) {
    int hr = hash[r];
    int hl = (l == 0 ? 0 : hash[l - 1]);
    return mul(sub(hr, hl), pw[hash.size() - l + 1]);
}
