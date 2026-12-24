#include "../utilities/template.h"
#include "../../content/graph/Arborescence.h"

int main() {
	// Enter a 1<->2 cycle, then expand the larger cycle with 3.
	vector<Arc> e = {{1,2,1}, {2,1,1}, {2,3,2}, {3,1,2},
		{0,2,8}, {0,2,4}, {1,1,-9}, {3,0,-10}};
	auto [cost, par] = dmst(4, 0, e);
	assert(cost == 7 && par == vi({-1, 2, 0, 2}));
	assert(dmst(4, 0, {{1,2,0}, {2,1,0}, {0,3,1}}).second.empty());
	assert(dmst(1, 0, {}).second == vi{-1});
	auto [neg, p] = dmst(3, 2, {{2,1,-4}, {1,0,3}, {2,0,9}});
	assert(neg == -1 && p == vi({1, 2, -1}));
	cout << "Tests passed!" << endl;
}
