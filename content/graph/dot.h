/**
 * Author: chilli, pajenegod
 * Date: 2020-02-20
 * License: CC0
 * Source: Folklore
 * Description: finds dots in graph
 * or undirected.
 * Time: $O(N \log N + Q)$
 * Status: stress-tested
 */
#pragma once

void dots(int v, vector<vector<int>>& g, vector<bool>& used, vector<int>& h, vector<int>& d, int p = -1) {
	used[v] = 1;
	d[v] = h[v] = (p == -1 ? 0 : h[p] + 1);
	int children = 0;
	for (int u : g[v]) {
		if (u != p) {
			if (used[u])
				d[v] = min(d[v], h[u]);
			else {
				dfs(u, g, used, h, d, v);
				d[v] = min(d[v], d[u]);
				if (h[v] <= d[u] && p != -1) {
                    // v - dot
				}
				children++;
			}
		}
	}
	if (p == -1 && children > 1) {
        // v - root and dot
	}
}