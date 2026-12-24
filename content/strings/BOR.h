/**
 * Author: Johan Sannemo
 * Date: 2016-12-15
 * License: CC0
 * Description: Двоичный бор хранит числа с повторами. Сначала \texttt{init()},
 * затем \texttt{add(x)} добавляет число, \texttt{emplace(x)} удаляет
 * одну имеющуюся копию. На непустом боре \texttt{find(x)} ищет
 * $\max_y(x\oplus y)$: от старших битов к младшим выбираем противоположный
 * бит, если эта ветвь не пуста. Числа и ответ занимают до 35 бит.
 * Time: O(35) на операцию.
 */
#pragma once

struct node {
	int cnt;
	int go[2]; // map<int, int> go;
	node() {
		cnt = 0;
		for (int i = 0; i < 2; i++) {
			go[i] = -1;
		}
	}
};
vector<node> trie;
void init() {
	trie.emplace_back();
}
void add(bitset<35> x) {
	int v = 0;
	for (int i = 34; i >= 0; i--) {
		//cout << x[i];
		if (trie[v].go[x[i]] == -1) {
			trie.emplace_back();
			trie[v].go[x[i]] = trie.size() - 1;
		}
		v = trie[v].go[x[i]];
		trie[v].cnt++;
	}
}
void emplace(bitset<35> x) {
	int v = 0;
	for (int i = 34; i >= 0; i--) {
		v = trie[v].go[x[i]];
		trie[v].cnt--;
	}
}
ll find(bitset<35> x) {
	int v = 0;
	string s;
	for (int i = 34; i >= 0; i--) {
		if (trie[v].go[(x[i] + 1) % 2] != -1 && trie[trie[v].go[(x[i] + 1) % 2]].cnt > 0) {
			v = trie[v].go[(x[i] + 1) % 2];
			s.push_back(char(1 + '0'));
		}
		else if (trie[trie[v].go[x[i]]].cnt > 0) {
			v = trie[v].go[x[i]];
			s.push_back(char(0 + '0'));
		}
		else {
			break;
		}
	}
	//reverse(s.begin(), s.end());
	bitset<35> st(s);
	return st.to_ullong();
}
