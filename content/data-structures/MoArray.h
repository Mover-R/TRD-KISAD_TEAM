/**
 * Author: KISAD TEAM
 * Description: Мо на массиве: число различных значений на $[l,r)$.
 * Запросы нумеруем от нуля. Сортируем по блоку левого конца,
 * правый ведём змейкой. Сперва расширяем окно, потом сужаем.
 * Для другой задачи поменяй \texttt{add}, \texttt{remove} и ответ.
 * Usage: Mo m(a); auto ans = m.solve({{l,r,0}, {0,n,1}});
 * Time: В среднем $O((N+Q)\sqrt N + Q \log Q)$.
 */
#pragma once

struct Mo {
	struct Query { int l, r, id; };
	vi a;
	unordered_map<int, int> cnt;
	int distinct = 0;
	Mo(const vi& v) : a(v) {}
	void add(int i) {
		if (++cnt[a[i]] == 1) ++distinct;
	}
	void remove(int i) {
		if (--cnt[a[i]] == 0) --distinct;
	}
	vi solve(vector<Query> q) {
		cnt.clear();
		distinct = 0;
		int b = max(1, (int)sqrt(sz(a)));
		sort(all(q), [b](Query x, Query y) {
			int bx = x.l/b, by = y.l/b;
			if (bx != by) return bx < by;
			return bx % 2 ? x.r > y.r : x.r < y.r;
		});
		int l = 0, r = 0;
		vi ans(sz(q));
		for (auto [L, R, id] : q) {
			while (l > L) add(--l);
			while (r < R) add(r++);
			while (l < L) remove(l++);
			while (r > R) remove(--r);
			ans[id] = distinct;
		}
		return ans;
	}
};
