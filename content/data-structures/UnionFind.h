/**
 * Author: Lukas Polacek
 * Date: 2009-10-26
 * License: CC0
 * Source: folklore
 * Description: DSU со сжатием путей. В корне хранится размер со знаком минус,
 * иначе родитель. \texttt{unite} возвращает true, если компоненты были разными.
 * Time: $O(\alpha(N))$
 */
#pragma once

struct DSU {
	vi e;
	DSU(int n) : e(n, -1) {}
	int find(int v) {
		return e[v] < 0 ? v : e[v] = find(e[v]);
	}
	int size(int v) { return -e[find(v)]; }
	bool unite(int a, int b) {
		a = find(a), b = find(b);
		if (a == b) return false;
		if (e[a] > e[b]) swap(a, b);
		e[a] += e[b];
		e[b] = a;
		return true;
	}
	bool sameSet(int a, int b) { return find(a) == find(b); }
	bool join(int a, int b) { return unite(a, b); } /// exclude-line: legacy UF
};
using UF = DSU; /// exclude-line: legacy graph and geometry tests
