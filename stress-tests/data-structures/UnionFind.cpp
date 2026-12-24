#include "../utilities/template.h"

#include "../../content/data-structures/UnionFind.h"

int main() {
	DSU d(4);
	assert(d.unite(0, 1));
	assert(!d.unite(1, 0));
	assert(!d.unite(2, 2));
	assert(d.size(0) == 2 && d.size(2) == 1);
	assert(d.unite(2, 3));
	assert(d.unite(0, 3));
	rep(i,0,4) {
		assert(d.find(i) == d.find(0));
		assert(d.size(i) == 4);
	}
	cout << "Tests passed!\n";
}
