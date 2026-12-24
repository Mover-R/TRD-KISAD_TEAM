/**
 * Author: chilli, pajenegod, KISAD TEAM
 * Description: Точки сочленения неориентированного графа.
 * Для некорневой вершины достаточно одного ребёнка, из поддерева
 * которого нельзя подняться строго выше неё. Для корня нужны
 * хотя бы два ребёнка в дереве DFS.
 * Time: $O(V+E)$.
 */
#pragma once

vi dots(const vector<vi>& g) {
	int n = sz(g), timer = 0;
	vi tin(n), low(n), cut(n), ans;
	function<void(int,int)> dfs = [&](int v, int p) {
		tin[v] = low[v] = ++timer;
		int children = 0;
		for (int u : g[v]) {
			if (u == p) continue;
			if (tin[u]) low[v] = min(low[v], tin[u]);
			else {
				dfs(u,v);
				low[v] = min(low[v], low[u]);
				if (p != -1 && low[u] >= tin[v]) cut[v] = 1;
				children++;
			}
		}
		if (p == -1 && children > 1) cut[v] = 1;
	};
	rep(v,0,n) if (!tin[v]) dfs(v,-1);
	rep(v,0,n) if (cut[v]) ans.push_back(v);
	return ans;
}
