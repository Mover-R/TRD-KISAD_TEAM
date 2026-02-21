/**
 * Author: Lukas Polacek
 * Date: 2009-10-26
 * License: CC0
 * Source: folklore
 * Description: Disjoint-set data structure.
 * Time: $O(\alpha(N))$
 */
#pragma once

const int MAXN = 1e5;
int p[MAXN], s[MAXN];
int leader(int v) {
    return (p[v] == v) ? v : p[v] = leader(p[v]);
}
void unite(int a, int b) {
    a = leader(a), b = leader(b);
    if (s[a] > s[b])
        swap(a, b);
    s[b] += s[a];
    p[a] = b;
}
void init(int n) {
    for (int i = 0; i < n; i++)
        p[i] = i, s[i] = 1;
}
