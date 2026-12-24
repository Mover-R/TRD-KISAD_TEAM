/**
 * Author: chilli, pajenegod, KISAD TEAM
 * Description: Дейкстра. Из вершины $s$ по рёбрам (сосед, вес),
 * веса неотрицательны. Недостижимым соответствует LLONG\_MAX.
 * Для плотного графа достаточно массива. Для разреженного берём
 * set (удаляем старую пару) или кучу (пропускаем устаревшие пары).
 * Time: $O(V^2+E)$, $O(V+E\log V)$, $O(V+E\log E)$.
 */
#pragma once

using Graph = vector<vector<pair<int,ll>>>;
vector<ll> dijkstraArray(const Graph& g, int s) {
	int n = sz(g);
	vector<ll> d(n, LLONG_MAX);
	vi used(n);
	d[s] = 0;
	rep(i,0,n) {
		int v = -1;
		rep(u,0,n) if (!used[u] && (v < 0 || d[u] < d[v]))
			v = u;
		if (d[v] == LLONG_MAX) break;
		used[v] = 1;
		for (auto [u,w] : g[v])
			if (w < d[u]-d[v]) d[u] = d[v]+w;
	}
	return d;
}
vector<ll> dijkstraSet(const Graph& g, int s) {
	vector<ll> d(sz(g), LLONG_MAX);
	d[s] = 0;
	set<pair<ll,int>> q = {{0,s}};
	while (!q.empty()) {
		auto [dist,v] = *q.begin(); q.erase(q.begin());
		for (auto [u,w] : g[v]) if (w < d[u]-dist) {
			q.erase({d[u],u});
			d[u] = dist+w;
			q.insert({d[u],u});
		}
	}
	return d;
}
vector<ll> dijkstraHeap(const Graph& g, int s) {
	vector<ll> d(sz(g), LLONG_MAX);
	d[s] = 0;
	using P = pair<ll,int>;
	priority_queue<P, vector<P>, greater<P>> q;
	q.push({0,s});
	while (!q.empty()) {
		auto [dist,v] = q.top(); q.pop();
		if (dist != d[v]) continue;
		for (auto [u,w] : g[v]) if (w < d[u]-dist) {
			d[u] = dist+w;
			q.push({d[u],u});
		}
	}
	return d;
}
