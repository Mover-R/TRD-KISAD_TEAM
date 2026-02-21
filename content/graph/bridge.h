/**
 * Author: chilli, pajenegod
 * Date: 2020-02-20
 * License: CC0
 * Source: Folklore
 * Description: Finds bridges in graph
 * or undirected.
 * Time: $O(N \log N + Q)$
 * Status: stress-tested
 */
#pragma once

void bridges(int v, vector<vector<int>>& g, vector<bool>& used, vector<int>& h, vector<int>& d, int p = -1) {
	used[v] = true;
	d[v] = h[v] = (p == -1 ? 0 : h[p] + 1);
	for (int u : g[v]) {
		if (u != p) {
			if (used[u]) // reversed edge
				d[v] = min(d[v], h[u]);
			else { // straight edge
				dfs(u, g, used, h, d, v);
				d[v] = min(d[v], d[u]);
				if (h[v] < d[u]) {
                    // if we cant go higher to v or upper
                    // then (v - u) is bridge
				}
			}
		}
	}
}