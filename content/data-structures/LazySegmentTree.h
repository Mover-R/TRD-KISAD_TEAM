/**
 * Author: Simon Lindholm
 * Date: 2016-10-08
 * License: CC0
 * Source: me
 * Description: Segment tree with ability to add or set values of large intervals, and compute max of intervals.
 * Can be changed to other things.
 * Use with a bump allocator for better performance, and SmallPtr or implicit indices to save memory.
 * Time: O(\log N).
 * Usage: Node* tr = new Node(v, 0, sz(v));
 * Status: stress-tested a bit
 */
#pragma once

#include "../various/BumpAllocator.h"
const int N = (int)1e5;
int d[N];
int Push[N];
void push(int v) {
	if (Push[v] == 0)return;
	d[v * 2] += Push[v];
	d[v * 2 + 1] += Push[v];

	Push[v * 2] += Push[v];
	Push[v * 2 + 1] += Push[v];

	Push[v] = 0;
}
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
		Push[v] += val;
		d[v] += val;
		return;
	}
	int m = (r + l) / 2;
	push(v);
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
	push(v);
	return max(get(v * 2, l, m, ql, qr), get(v * 2 + 1, m + 1, r, ql, qr));
}
