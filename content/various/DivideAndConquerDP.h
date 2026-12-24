/**
 * Author: Simon Lindholm
 * License: CC0
 * Source: Codeforces
 * Description: Для $1\le L\le i < R$ ищем $\min_{0\le k<i} f(i,k)$.
 * Наименьший оптимальный $k$ должен не убывать. В \texttt{res[i]}
 * получаем пару (индекс, минимум). Пример: разрезаем отрезок длины
 * $i$ на две части с минимальной суммой квадратов длин.
 * Usage: DP d;
 * d.f = [](int i, int k) { return 1LL*k*k+1LL*(i-k)*(i-k); };
 * d.solve(1, n+1);
 * Time: $O(R\log R)$ при $O(1)$ на переход.
 */
#pragma once

struct DP { // Modify at will:
	int lo(int) { return 0; }
	int hi(int ind) { return ind; }
	function<ll(int,int)> f;
	vector<pair<int,ll>> res;

	void rec(int L, int R, int LO, int HI) {
		if (L >= R) return;
		int mid = L + (R - L) / 2;
		pair<ll, int> best(LLONG_MAX, LO);
		rep(k, max(LO,lo(mid)), min(HI,hi(mid)))
			best = min(best, make_pair(f(mid, k), k));
		res[mid] = {best.second, best.first};
		rec(L, mid, LO, best.second+1);
		rec(mid+1, R, best.second, HI);
	}
	void solve(int L, int R) {
		res.resize(R);
		rec(L, R, 0, R);
	}
};
