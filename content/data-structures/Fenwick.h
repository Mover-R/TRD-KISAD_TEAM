/**
 * Author: KISAD TEAM
 * Description: Скопируй первый блок для 1D, первые два для 2D, все три для 3D.
 * Индексы с нуля. \texttt{add} прибавляет в точке, \texttt{sum} принимает
 * сначала левый, потом правый угол (правая граница по каждой оси не входит).
 * Для неотрицательного массива \texttt{lower\_bound(x)} ищет первый индекс $i$
 * с суммой по $[0,i+1)$ не меньше $x$, иначе возвращает $n$.
 * Usage: Fenwick2D t(n,m); t.add(x,y,5); t.sum(x1,y1,x2,y2);
 * Time: $O(\log^d N)$; память $O(n_1 \cdots n_d)$.
 */
#pragma once

struct Fenwick {
	int n;
	vector<ll> t;
	Fenwick(int n) : n(n), t(n+1) {}
	void add(int i, ll x) {
		for (++i; i <= n; i += i & -i) t[i] += x;
	}
	ll pref(int r) const {
		ll ans = 0;
		for (; r; r -= r & -r) ans += t[r];
		return ans;
	}
	ll sum(int l, int r) const { return pref(r) - pref(l); }
	int lower_bound(ll x) const {
		int i = 0, step = 1;
		while (step <= n/2) step *= 2;
		for (; step; step /= 2) {
			int j = i + step;
			if (j <= n && t[j] < x) {
				i = j;
				x -= t[j];
			}
		}
		return i;
	}
};

struct Fenwick2D {
	int n;
	vector<Fenwick> t;
	Fenwick2D(int n, int m) : n(n), t(n+1, Fenwick(m)) {}
	void add(int x, int y, ll v) {
		for (++x; x <= n; x += x & -x) t[x].add(y, v);
	}
	ll pref(int x, int y1, int y2) const {
		ll ans = 0;
		for (; x; x -= x & -x) ans += t[x].sum(y1, y2);
		return ans;
	}
	ll sum(int x1, int y1, int x2, int y2) const {
		return pref(x2, y1, y2) - pref(x1, y1, y2);
	}
};

struct Fenwick3D {
	int n;
	vector<Fenwick2D> t;
	Fenwick3D(int n, int m, int k)
		: n(n), t(n+1, Fenwick2D(m, k)) {}
	void add(int x, int y, int z, ll v) {
		for (++x; x <= n; x += x & -x) t[x].add(y, z, v);
	}
	ll pref(int x, int y1, int z1, int y2, int z2) const {
		ll ans = 0;
		for (; x; x -= x & -x)
			ans += t[x].sum(y1, z1, y2, z2);
		return ans;
	}
	ll sum(int x1, int y1, int z1,
	       int x2, int y2, int z2) const {
		return pref(x2, y1, z1, y2, z2)
		     - pref(x1, y1, z1, y2, z2);
	}
};
