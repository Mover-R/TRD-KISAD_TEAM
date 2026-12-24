/**
 * Author: Simon Lindholm, KISAD TEAM
 * Date: 2016-03-22
 * License: CC0
 * Source: hacKIT, NWERC 2015
 * Description: Множество без повторов. Для дублей храни пары (значение, id).
 * Time: O(\log N)
 */
#pragma once

#include <functional> /** keep-include */
#include <iostream> /** keep-include */
#include <ext/pb_ds/assoc_container.hpp> /** keep-include */
#include <ext/pb_ds/tree_policy.hpp> /** keep-include */
namespace pb = __gnu_pbds;
template<class T>
using ordered_set = pb::tree<T, pb::null_type, std::less<T>,
	pb::rb_tree_tag, pb::tree_order_statistics_node_update>;

void example() {
	ordered_set<int> s;
	s.insert(8); s.insert(5);
	int k = s.order_of_key(8);  // 1 element < 8
	auto it = s.find_by_order(0); // 5 (zero-based)
	std::cout << (it != s.end() && *it == 5) << ' ' << k;
	s.erase(5);
}
