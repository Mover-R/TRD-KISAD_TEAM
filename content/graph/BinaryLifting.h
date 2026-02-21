/**
 * Author: Johan Sannemo
 * Date: 2015-02-06
 * License: CC0
 * Source: Folklore
 * Description: Calculate power of two jumps in a tree,
 * to support fast upward jumps and LCAs.
 * Assumes the root node points to itself.
 * Time: construction $O(N \log N)$, queries $O(\log N)$
 * Status: Tested at Petrozavodsk, also stress-tested via LCA.cpp
 */
#pragma once


const int MAXN = 1e6;
int tin[MAXN], tout[MAXN];

void dfs(int v, vector<vector<int>>& g, vector<bool>& used, int &t) {
    used[v] = 1;
    tin[v] = t++;
    for (auto to : g[v]) {
        if (!used[to]) dfs(to, g, used, t);
    }
    tout[v] = t++;
}
void binup(vector<int>& p, vector<vector<int>>& up, int n) {
    for (int v = 0; v < n; v++) {
        up[v][0] = p[v];
    }
    for (int k = 1; k < 64; k++) {
        for (int v = 0; v < n; v++) {
            up[v][k] = up[up[v][k - 1]][k - 1];
        }
    }
}
bool parent(int v, int u) {
    if (tin[v] <= tin[u] && tout[v] >= tout[u]) return 1;
    return 0;
}
int LCA(int v, int u, vector<vector<int>>& up) {
    if (parent(v, u)) return v;
    if (parent(u, v)) return u;
    for (int k = 63; k >= 0; k--) {
        if (!parent(up[v][k], u)) {
            v = up[v][k];
        }
    }
    return up[v][0];
}