/**
 * Author: KISAD TEAM
 * Description: Вес минимального остова неориентированного графа.
 * Краскал перебирает рёбра по весу и объединяет разные компоненты.
 * Прим наращивает дерево из вершины 0 самым дешёвым выходящим ребром;
 * в списки смежности записать оба направления как (сосед, вес).
 * Если граф несвязный, оба возвращают \texttt{nullopt}.
 * Time: $O(V+E\log E)$.
 */
#pragma once

#include "../data-structures/UnionFind.h"

struct Edge { int a, b; ll w; };
optional<ll> kruskal(int n, vector<Edge> edges) {
	sort(all(edges), [](Edge a, Edge b){ return a.w < b.w; });
	DSU d(n);
	ll sum = 0;
	int cnt = 0;
	for (auto [u,v,w] : edges) if (d.unite(u,v)) {
		sum += w;
		cnt++;
	}
	if (cnt < n-1) return nullopt;
	return sum;
}

using Graph = vector<vector<pair<int,ll>>>;
optional<ll> prim(const Graph& g) {
	if (g.empty()) return 0;
	using P = pair<ll,int>;
	priority_queue<P, vector<P>, greater<P>> q;
	vi used(sz(g));
	ll sum = 0;
	q.push({0,0});
	while (!q.empty()) {
		auto [w,v] = q.top(); q.pop();
		if (used[v]) continue;
		used[v] = 1;
		sum += w;
		for (auto [u,c] : g[v]) if (!used[u]) q.push({c,u});
	}
	if (count(all(used), 0)) return nullopt;
	return sum;
}
