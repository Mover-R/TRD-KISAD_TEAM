/**
 * Author: Johan Sannemo, KISAD TEAM
 * License: CC0
 * Description: Двоичные подъёмы. У корня родитель он сам.
 * В строке $k$ таблицы лежит предок на $2^k$ рёбер выше.
 * Для \texttt{jump} число шагов от 0 до глубины вершины.
 * Для LCA выравниваем глубины и поднимаем обе вершины
 * максимально высоко, пока их предки ещё разные.
 * Time: $O(N\log N)$ на построение, $O(\log N)$ на запрос.
 */
#pragma once

vector<vi> treeJump(const vi& par) {
	vector<vi> up{par};
	for (int k = 1; (1LL << k) < sz(par); k++) {
		vi row(sz(par));
		rep(v,0,sz(par)) row[v] = up[k-1][up[k-1][v]];
		up.push_back(move(row));
	}
	return up;
}
int jump(const vector<vi>& up, int v, int steps) {
	rep(k,0,sz(up)) if (steps >> k & 1) v = up[k][v];
	return v;
}
int lca(const vector<vi>& up, const vi& d, int a, int b) {
	if (d[a] < d[b]) swap(a,b);
	a = jump(up, a, d[a]-d[b]);
	if (a == b) return a;
	for (int k = sz(up)-1; k >= 0; k--)
		if (up[k][a] != up[k][b])
			a = up[k][a], b = up[k][b];
	return up[0][a];
}
