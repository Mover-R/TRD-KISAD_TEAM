/**
 * Author: chilli, pajenegod
 * Date: 2020-02-20
 * License: CC0
 * Source: Folklore
 * Description: Data structure for computing lowest common ancestors in a tree
 * (with 0 as root). C should be an adjacency list of the tree, either directed
 * or undirected.
 * Time: $O(N \log N + Q)$
 * Status: stress-tested
 */
#pragma once

#include "../data-structures/RMQ.h"
const int MAXN = 1e6;
int tin[MAXN], tout[MAXN];
void dfs(int v, vector<vector<int>>& g, vector<bool>& used, vector<int> &p, vector<int> &d, vector<int> &w, int par, int &t) {
    used[v] = 1;
    d[v] = (v == 0 ? w[v] : d[par] + w[v]);
    tin[v] = t++;
    for (auto to : g[v]) {
        if (!used[to]) {
            p[to] = v;
            dfs(to, g, used, p, d, w, v, t);
        }
    }
    tout[v] = t++;
}
void binup(vector<int>& p, vector<vector<int>>& up, int n) {
    for (int v = 0; v < n; v++) {
        up[v][0] = p[v];
    }

    for (int k = 1; k < 32; k++) {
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
    for (int k = 31; k >= 0; k--) {
        if (!parent(up[v][k], u)) {
            v = up[v][k];
        }
    }
    return up[v][0];
}

void solve() {
    int n; cin >> n;
    vector<int> w(n);
    for (int i = 0; i < n; i++) cin >> w[i];
    vector<int> p(n); vector<vector<int>> g(n), up(n, vector<int>(32));
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b; a--; b--;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vector<int> dist(n);
    vector<bool> used(n);
    int t = 0;
    dfs(0, g, used, p, dist, w, 0, t);
    binup(p, up, n);

    int q; cin >> q;
    while (q--) {
        int a, b; cin >> a >> b; a--; b--;
        int ans = dist[a] + dist[b];
        //cout << "a";
        int lca = LCA(a, b, up);
        //cout << "b\n";
        ans -= 2 * dist[lca]; ans += w[lca];
        //cout << dist[a] << ' ' << dist[b] << " " << dist[lca] << "\n";
        cout << ans << "\n";
    }
}
