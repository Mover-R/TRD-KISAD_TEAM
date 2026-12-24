/**
 * Author: KISAD TEAM
 * Description: Чу--Лю/Эдмондс. Минимальный ориентированный остов
 * из заданного корня: вес и родители (у корня $-1$). Пустой массив
 * означает, что остова нет. Выбираем самое дешёвое входящее ребро
 * каждой вершины, кроме корня. Циклы сжимаем; за новое ребро платим
 * только разницу с заменённым. При возврате раскрываем циклы.
 * Time: $O(VE)$ по времени и памяти в худшем случае.
 */
#pragma once

struct Arc { int a, b; ll w; };
vi incoming(int n, int root, const vector<Arc>& e) {
	vi in(n, -1), id(n, -1), seen(n, -1);
	rep(i,0,sz(e)) {
		auto [u,v,w] = e[i];
		if (v != root && u != v &&
			(in[v] < 0 || w < e[in[v]].w)) in[v] = i;
	}
	rep(v,0,n) if (v != root && in[v] < 0) return {};

	int k = 0;
	seen[root] = root;
	rep(v,0,n) {
		int u = v;
		while (seen[u] < 0) {
			seen[u] = v;
			u = e[in[u]].a;
		}
		if (u != root && seen[u] == v) {
			while (id[u] < 0) {
				id[u] = k;
				u = e[in[u]].a;
			}
			k++;
		}
	}
	if (!k) return in;
	rep(v,0,n) if (id[v] < 0) id[v] = k++;
	vector<Arc> next;
	vi orig;
	rep(i,0,sz(e)) {
		auto [u,v,w] = e[i];
		if (v == root || id[u] == id[v]) continue;
		next.push_back({id[u], id[v], w - e[in[v]].w});
		orig.push_back(i);
	}
	vi take = incoming(k, id[root], next);
	if (take.empty()) return {};
	for (int j : take) if (j >= 0) {
		int i = orig[j];
		in[e[i].b] = i;
	}
	return in;
}
pair<ll, vi> dmst(int n, int root, const vector<Arc>& e) {
	vi par = incoming(n, root, e);
	if (par.empty()) return {-1, {}};
	ll cost = 0;
	for (int& i : par) if (i >= 0) {
		cost += e[i].w;
		i = e[i].a;
	}
	return {cost, par};
}
