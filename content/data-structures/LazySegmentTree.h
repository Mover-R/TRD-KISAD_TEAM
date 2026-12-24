/**
 * Author: Simon Lindholm, KISAD TEAM
 * License: CC0
 * Description: Прибавление, присваивание и максимум на $[l,r)$. Метка вершины
 * уже учтена в максимуме, но ещё не передана детям. Присваивание стирает
 * прежнюю метку, прибавление меняет её значение.
 * Usage: LazySegTree t(n); t.set(l,r,x);
 * t.add(l,r,y); ll mx = t.query(l,r);
 * Time: O(\log N)
 */
#pragma once

struct LazySegTree {
	int n;
	vector<ll> mx, lazy;
	vector<char> hasSet;
	LazySegTree(int n) : n(n), mx(4*n), lazy(4*n), hasSet(4*n) {}
	LazySegTree(const vector<ll>& a) : LazySegTree(sz(a)) {
		if (n) build(1, 0, n, a);
	}
	void build(int v, int l, int r, const vector<ll>& a) {
		if (r-l == 1) { mx[v] = a[l]; return; }
		int m = (l+r)/2;
		build(2*v, l, m, a);
		build(2*v+1, m, r, a);
		mx[v] = max(mx[2*v], mx[2*v+1]);
	}
	void apply(int v, ll x, bool assign) {
		if (assign) {
			hasSet[v] = true;
			mx[v] = lazy[v] = x;
		} else {
			mx[v] += x;
			lazy[v] += x;
		}
	}
	void push(int v) {
		apply(2*v, lazy[v], hasSet[v]);
		apply(2*v+1, lazy[v], hasSet[v]);
		hasSet[v] = false;
		lazy[v] = 0;
	}
	void update(int v, int l, int r, int a, int b,
	            ll x, bool assign) {
		if (r <= a || b <= l) return;
		if (a <= l && r <= b) return apply(v, x, assign);
		push(v);
		int m = (l+r)/2;
		update(2*v, l, m, a, b, x, assign);
		update(2*v+1, m, r, a, b, x, assign);
		mx[v] = max(mx[2*v], mx[2*v+1]);
	}
	ll get(int v, int l, int r, int a, int b) {
		if (r <= a || b <= l) return LLONG_MIN;
		if (a <= l && r <= b) return mx[v];
		push(v);
		int m = (l+r)/2;
		return max(get(2*v, l, m, a, b),
		           get(2*v+1, m, r, a, b));
	}
	void add(int l, int r, ll x) { update(1,0,n,l,r,x,false); }
	void set(int l, int r, ll x) { update(1,0,n,l,r,x,true); }
	ll query(int l, int r) { return get(1,0,n,l,r); }
};
