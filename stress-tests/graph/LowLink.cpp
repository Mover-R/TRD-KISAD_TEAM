#include "../utilities/template.h"
#include "../../content/graph/bridge.h"
#include "../../content/graph/dot.h"

int main() {
	vector<vi> g = {{1,1}, {0,0,2}, {1}, {4,5}, {3}, {3}, {6}};
	auto b = bridges(g);
	for (auto& [u,v] : b) if (u > v) swap(u,v);
	sort(all(b));
	assert(b == vector<pii>({{1,2}, {3,4}, {3,5}}));
	assert(dots(g) == vi({1,3}));
	g = {{1,2}, {0,2}, {0,1}};
	assert(bridges(g).empty() && dots(g).empty());
	cout << "Tests passed!" << endl;
}
