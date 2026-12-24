#include "../utilities/template.h"
#include "../../content/data-structures/OrderStatisticTree.h"
#include "../../content/data-structures/HashMap.h"
#include "../../content/contest/Containers.h"

int main() {
	ordered_set<int> s;
	for (int x : {8, 3, 5, 5}) s.insert(x);
	assert(s.order_of_key(5) == 1 && *s.find_by_order(2) == 8);
	s.erase(5);
	assert(s.find_by_order(2) == s.end());
	h[-5] = 9;
	assert(h[-5] == 9);
	unordered_map<pii, int, PairHash> cnt;
	cnt[{3, -1}]++;
	assert((cnt[{-1, 3}] == 0 && cnt[{3, -1}] == 1));
	priority_queue<Node, vector<Node>, Cmp> q;
	q.push({1, 8});
	q.push({2, 3});
	q.push({3, 5});
	assert(q.top().v == 2);
	q.pop();
	assert(q.top().v == 3);
	cout << "Tests passed!\n";
}
