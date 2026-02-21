/**
 * Author: Johan Sannemo
 * Date: 2016-12-15
 * License: CC0
 * Description: pi[x] computes the length of the longest prefix of s that ends at x,
 * other than s[0...x] itself (abacaba -> 0010123).
 * Can be used to find all occurrences of a string.
 * Time: O(n)
 * Status: Tested on kattis:stringmatching
 */
#pragma once

vector<int> Pref_func(string &s) {
	int n = (int)s.size();
	vector<int> p(n, 0);
	for (int i = 1; i < n; i++) {
		int cur = p[i - 1];
		while (s[i] != s[cur] && cur > 0)
			cur = p[cur - 1];
		if (s[i] == s[cur])
			p[i] = cur + 1;
	}
	return p;
}
