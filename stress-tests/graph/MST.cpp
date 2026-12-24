#include "../utilities/template.h"
#include "../../content/graph/MST.h"

void check(int n, vector<Edge> edges, optional<ll> want) {
	Graph g(n);
	for (auto [u,v,w] : edges) {
		g[u].push_back({v,w});
		g[v].push_back({u,w});
	}
	assert(kruskal(n, edges) == want);
	assert(prim(g) == want);
}

int main() {
	check(1, {}, 0);
	check(3, {{0,1,1}}, nullopt);
	check(3, {{0,0,-9}, {0,1,4}, {1,0,-3}, {1,2,2}, {2,0,9}}, -1);
	check(3, {{0,1,2000000000}, {1,2,2000000000}}, 4000000000LL);
	cout << "Tests passed!" << endl;
}
