/**
 * Author: Lucian Bicsi
 * Date: 2017-10-31
 * License: CC0
 * Source: folklore
 * Description: Zero-indexed max-tree. Bounds are inclusive to the left and exclusive to the right.
 * Can be changed by modifying T, f and unit.
 * Time: O(\log N)
 * Status: stress-tested
 */
#pragma once

const int N = (int)1e5;
int d[N];
int merge(int a, int b) {
	return max(a, b);
}
void build(int v, int l, int r, vector<int>& a) {
	if (l == r) {
		d[v] = a[l];
		return;
	}
	int m = (r + l) / 2;
	build(v * 2, l, m, a); build(v * 2 + 1, m + 1, r, a);
	d[v] = merge(d[v * 2], d[v * 2 + 1]);
}
void change(int v, int l, int r, int ql, int qr, int val) {
	if (l > qr || r < ql) {
		return;
	}
	if (l >= ql && r <= qr) {
		d[v] += val;
		return;
	}
	int m = (r + l) / 2;
	change(v * 2, l, m, ql, qr, val); change(v * 2 + 1, m + 1, r, ql, qr, val);
	d[v] = merge(d[v * 2], d[v * 2 + 1]);
}
int get(int v, int l, int r, int ql, int qr) {
	if (l > qr || r < ql) {
		return -1e9;
	}
	if (l >= ql && r <= qr) {
		return d[v];
	}
	int m = (r + l) / 2;
	return max(get(v * 2, l, m, ql, qr), get(v * 2 + 1, m + 1, r, ql, qr));
}
