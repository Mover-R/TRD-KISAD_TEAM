#include "../utilities/template.h"
#include "../../content/graph/Kosaraju.h"
#include "../../content/graph/TopoSort.h"

int main() {
	Kosaraju s;
	s.g = {{1}, {0, 2, 2}, {3}, {2}, {}};
	s.build();
	assert(sz(s.dag) == 3);
	assert(s.comp[0] == s.comp[1] && s.comp[2] == s.comp[3]);
	assert(s.comp[1] < s.comp[2]);
	assert(s.dag[s.comp[1]] == vi{s.comp[2]});
	assert(s.dag[s.comp[2]].empty() && s.dag[s.comp[4]].empty());
	assert(sz(topoSort(s.dag)) == 3);
	s.g[2].push_back(0);
	s.build();
	assert(sz(s.dag) == 2 && s.comp[0] == s.comp[3]);
	assert(s.dag[s.comp[0]].empty());
	cout << "Tests passed!" << endl;
}
