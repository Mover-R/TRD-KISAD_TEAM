#include "../utilities/template.h"
#include "../../content/graph/deikstra.h"

int main() {
	Graph g = {{{1,2}}, {{3,2000000000}}, {{0,0},{1,15},{0,8}}, {}, {{1,1}}};
	vector<ll> want = {0, 2, 0, 2000000002LL, LLONG_MAX};
	assert(dijkstraArray(g, 2) == want);
	assert(dijkstraSet(g, 2) == want);
	assert(dijkstraHeap(g, 2) == want);
	cout << "Tests passed!" << endl;
}
