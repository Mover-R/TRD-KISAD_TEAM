/**
 * Author: KISAD TEAM
 * Description: Корневая декомпозиция. Храним сумму каждого блока.
 * На $[l,r)$ края считаем по одному элементу, середину целыми блоками.
 * При присваивании меняется сумма только одного блока.
 * Usage: Sqrt t(a); t.update(i, x); ll ans = t.sum(l, r);
 * Time: Присваивание $O(1)$, сумма $O(\sqrt N)$.
 */
#pragma once

struct Sqrt {
	vector<ll> a, blocks;
	int b;
	Sqrt(const vector<ll>& v) : a(v) {
		b = max(1, (int)sqrt(sz(a)));
		blocks.resize((sz(a)+b-1)/b);
		rep(i,0,sz(a)) blocks[i/b] += a[i];
	}
	void update(int i, ll x) {
		blocks[i/b] += x - a[i];
		a[i] = x;
	}
	ll sum(int l, int r) const {
		ll ans = 0;
		while (l < r && l % b) ans += a[l++];
		while (l+b <= r) {
			ans += blocks[l/b];
			l += b;
		}
		while (l < r) ans += a[l++];
		return ans;
	}
};
