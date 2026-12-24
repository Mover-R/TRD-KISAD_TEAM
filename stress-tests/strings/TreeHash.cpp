#include "../utilities/template.h"
#include "../../content/strings/TreeHash.h"

int main() {
	vector<vi> g = {{1, 2}, {0}, {0, 3}, {2}};
	ll h = treeHash(0, -1, g);
	reverse(all(g[0]));
	assert(treeHash(0, -1, g) == h);
	assert(treeHash(2, -1, g) == h);
	assert(treeHash(1, -1, g) != h);
	assert(treeHash(1, 0, g) == treeHash(0, -1, {{}}));
	vector<vi> star = {{1, 2, 3}, {0}, {0}, {0}};
	assert(treeHash(0, -1, star) != h);
	cout << "Tests passed!\n";
}
