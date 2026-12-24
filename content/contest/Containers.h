/**
 * Author: KISAD TEAM
 * Description: Пара из двух 32-битных чисел как ключ. В очереди
 * первым выйдет узел с наименьшим расстоянием.
 */
#pragma once

struct PairHash {
	size_t operator()(pii p) const {
		uint64_t x = uint32_t(p.first);
		return hash<uint64_t>{}((x << 32) | uint32_t(p.second));
	}
};
unordered_map<pii, int, PairHash> cnt; // ++cnt[{x,y}];

struct Node { int v; ll dist; };
struct Cmp {
	bool operator()(const Node& a, const Node& b) const {
		return a.dist > b.dist; // min-heap
	}
};
priority_queue<Node, vector<Node>, Cmp> pq;
// pq.push({v,d}); auto [u,w] = pq.top(); pq.pop();
