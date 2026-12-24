/**
 * Author: KISAD TEAM
 * Description: Косарайю и конденсация. 1. DFS по всем вершинам,
 * записать вершины при выходе (не алгоритм Кана: тут есть циклы).
 * 2. Развернуть рёбра. 3. Идти с конца списка, каждый новый DFS
 * на обратном графе красит одну компоненту сильной связности.
 * 4. Соединить разные цвета, убрать дубли. Номера компонент
 * уже в топологическом порядке: каждое ребро идёт от меньшего к большему.
 * Usage: Kosaraju s; s.g = g; s.build(); // s.comp[v], s.dag
 * Time: $O(V+E)$ до удаления дублей; с сортировкой $O(V+E\log E)$.
 */
#pragma once

struct Kosaraju {
	vi order, comp;
	vector<vi> g, rg, dag;
	void dfs1(int v) {
		comp[v] = 0;
		for (int u : g[v]) if (comp[u] < 0) dfs1(u);
		order.push_back(v);
	}
	void dfs2(int v, int color) {
		comp[v] = color;
		for (int u : rg[v]) if (comp[u] < 0) dfs2(u, color);
	}
	void build() {
		int n = sz(g), k = 0;
		order.clear();
		comp.assign(n, -1);
		rep(v,0,n) if (comp[v] < 0) dfs1(v);
		rg.assign(n, {});
		rep(v,0,n) for (int u : g[v]) rg[u].push_back(v);
		comp.assign(n, -1);
		reverse(all(order));
		for (int v : order) if (comp[v] < 0) dfs2(v, k++);
		dag.assign(k, {});
		rep(v,0,n) for (int u : g[v])
			if (comp[v] != comp[u])
				dag[comp[v]].push_back(comp[u]);
		for (vi& e : dag) {
			sort(all(e));
			e.erase(unique(all(e)), e.end());
		}
	}
};
