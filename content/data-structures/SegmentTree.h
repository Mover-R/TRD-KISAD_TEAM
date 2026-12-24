/**
 * Author: Lucian Bicsi
 * Date: 2017-10-31
 * License: CC0
 * Source: folklore
 * Description: Присваивание в точке и максимум на $[l,r)$. Лист $i$ лежит в $s[n+i]$.
 * Usage: Tree t(n, 0); t.update(i, x); ll mx = t.query(l, r);
 * Time: O(\log N)
 */
#pragma once

struct Tree {
	static constexpr ll unit = LLONG_MIN;
	int n;
	vector<ll> s;
	Tree(int n = 0, ll x = unit) : n(n), s(2*n, x) {}
	Tree(const vector<ll>& a) : Tree(sz(a)) {
		copy(all(a), s.begin() + n);
		for (int i = n-1; i > 0; --i)
			s[i] = max(s[2*i], s[2*i+1]);
	}
	void update(int i, ll x) {
		s[i += n] = x;
		while (i > 1) {
			i /= 2;
			s[i] = max(s[2*i], s[2*i+1]);
		}
	}
	ll query(int l, int r) const {
		ll ans = unit;
		for (l += n, r += n; l < r; l /= 2, r /= 2) {
			if (l % 2) ans = max(ans, s[l++]);
			if (r % 2) ans = max(ans, s[--r]);
		}
		return ans;
	}
};
