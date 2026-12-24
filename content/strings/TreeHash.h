/**
 * Author: KISAD TEAM
 * Description: Хеш формы корневого дерева без меток. Кодируем вершину
 * парой скобок, внутри --- коды детей, отсортированные по хешу.
 * DFS возвращает хеш и $B^{\text{длина кода}}$, чтобы склеивать коды
 * так же, как строки. Порядок рёбер не важен, выбор корня важен.
 * Коллизии возможны. Для сравнения некорневых деревьев пробуйте их центры.
 * Usage: ll h = treeHash(0, -1, g);
 * Time: O(n \log n)
 */
#pragma once

#include "../contest/ModOps.h"

ll treeHash(int root, int parent, const vector<vi>& g) {
	const ll B = 911382323;
	using H = pair<ll, ll>;
	auto dfs = [&](auto&& self, int v, int p) -> H {
		vector<H> kids;
		for (int u : g[v]) if (u != p)
			kids.push_back(self(self, u, v));
		sort(all(kids));
		ll h = 1, pw = B; // '('
		for (auto [x, q] : kids) {
			h = add(mul(h, q), x);
			pw = mul(pw, q);
		}
		return {add(mul(h, B), 2), mul(pw, B)}; // ')'
	};
	return dfs(dfs, root, parent).first;
}
