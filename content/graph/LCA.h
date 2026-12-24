/**
 * Author: chilli, pajenegod, KISAD TEAM
 * License: CC0
 * Description: Корень 0, список смежности дерева. Строим порядок
 * входа для виртуального дерева и таблицу подъёмов. Если передать
 * веса вершин, можно считать сумму вдоль пути, включая оба конца:
 * из двух префиксов вычесть префиксы LCA и его родителя.
 * Usage: LCA t(g, w); int c = t.lca(u, v); ll s = t.sumPath(u, v);
 * Time: $O(N\log N)$ на построение, $O(\log N)$ на запрос.
 */
#pragma once

#include "BinaryLifting.h"

struct LCA {
	vi time, depth;
	vector<ll> sum;
	vector<vi> up;
	LCA(const vector<vi>& g, const vector<ll>& w = {})
		: time(sz(g)), depth(sz(g)), sum(sz(g)) {
		vi par(sz(g));
		int timer = 0;
		function<void(int)> dfs = [&](int v) {
			time[v] = timer++;
			if (!w.empty()) sum[v] = sum[par[v]] + w[v];
			for (int u : g[v]) if (u != par[v]) {
				par[u] = v;
				depth[u] = depth[v]+1;
				dfs(u);
			}
		};
		dfs(0);
		up = treeJump(par);
	}
	int lca(int u, int v) const {
		return ::lca(up, depth, u, v);
	}
	ll sumPath(int u, int v) const {
		int c = lca(u,v);
		return sum[u]+sum[v]-sum[c]-(c ? sum[up[0][c]] : 0);
	}
};
