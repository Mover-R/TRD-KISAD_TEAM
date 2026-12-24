/**
 * Author: chilli, pajenegod, KISAD TEAM
 * Description: Мосты неориентированного графа. Ребро дерева DFS
 * $(v,u)$ является мостом, если поддерево $u$ не имеет пути назад
 * к $v$ или выше по другому ребру. Пропускаем ровно одно ребро
 * к родителю, иначе кратные рёбра будут ошибочно считаться мостами.
 * Time: $O(V+E)$.
 */
#pragma once

vector<pii> bridges(const vector<vi>& g) {
	int n = sz(g), timer = 0;
	vi tin(n), low(n);
	vector<pii> ans;
	function<void(int,int)> dfs = [&](int v, int p) {
		tin[v] = low[v] = ++timer;
		for (int u : g[v]) {
			if (u == p) { p = -1; continue; }
			if (tin[u]) low[v] = min(low[v], tin[u]);
			else {
				dfs(u,v);
				low[v] = min(low[v], low[u]);
				if (low[u] > tin[v]) ans.push_back({v,u});
			}
		}
	};
	rep(v,0,n) if (!tin[v]) dfs(v,-1);
	return ans;
}
