/**
 * Author: Simon Lindholm
 * Date: 2015-02-18
 * License: CC0
 * Source: marian's (TC) code
 * Description: Ахо--Корасик ищет сразу весь словарь за один проход по тексту.
 * Полезен для поиска запрещённых слов и подсчёта вхождений с перекрытиями.
 * Строим бор, затем обходом в ширину заполняем переходы и ссылки
 * на длиннейший собственный суффикс, который тоже есть в боре.
 * \texttt{find(t)[i]} --- номер самого длинного образца, который
 * \textbf{заканчивается} в $i$, либо $-1$. \texttt{findAll(p,t)[i]} ---
 * все номера, которые \textbf{начинаются} в $i$, от коротких к длинным.
 * Для слов A, ABA в тексте ABA с позиции 0 начинаются оба,
 * а на позиции 2 заканчивается самое длинное слово ABA.
 * Чтобы только посчитать вхождения, суммируйте \texttt{N[n].nmatches}
 * после каждого перехода. Алфавит A--Z; повторы допустимы, пустые слова нет.
 * Usage: AhoCorasick ac(p); auto ans = ac.findAll(p, t);
 * Time: O(26S) на словарь суммарной длины $S$, O(|t|) на find,
 * O(|t|+k) на findAll для $k$ вхождений.
 * Status: stress-tested
 */
#pragma once

struct AhoCorasick {
	enum {alpha = 26, first = 'A'}; // change this!
	struct Node {
		// (nmatches is optional)
		int back, next[alpha], start = -1, end = -1, nmatches = 0;
		Node(int v) { memset(next, v, sizeof(next)); }
	};
	vector<Node> N;
	vi backp;
	void insert(string& s, int j) {
		assert(!s.empty());
		int n = 0;
		for (char c : s) {
			int& m = N[n].next[c - first];
			if (m == -1) { n = m = sz(N); N.emplace_back(-1); }
			else n = m;
		}
		if (N[n].end == -1) N[n].start = j;
		backp.push_back(N[n].end);
		N[n].end = j;
		N[n].nmatches++;
	}
	AhoCorasick(vector<string>& pat) : N(1, -1) {
		rep(i,0,sz(pat)) insert(pat[i], i);
		N[0].back = sz(N);
		N.emplace_back(0);

		queue<int> q;
		for (q.push(0); !q.empty(); q.pop()) {
			int n = q.front(), prev = N[n].back;
			rep(i,0,alpha) {
				int &ed = N[n].next[i], y = N[prev].next[i];
				if (ed == -1) ed = y;
				else {
					N[ed].back = y;
					(N[ed].end == -1 ? N[ed].end : backp[N[ed].start])
						= N[y].end;
					N[ed].nmatches += N[y].nmatches;
					q.push(ed);
				}
			}
		}
	}
	vi find(string word) {
		int n = 0;
		vi res; // ll count = 0;
		for (char c : word) {
			n = N[n].next[c - first];
			res.push_back(N[n].end);
			// count += N[n].nmatches;
		}
		return res;
	}
	vector<vi> findAll(vector<string>& pat, string word) {
		vi r = find(word);
		vector<vi> res(sz(word));
		rep(i,0,sz(word)) {
			int ind = r[i];
			while (ind != -1) {
				res[i - sz(pat[ind]) + 1].push_back(ind);
				ind = backp[ind];
			}
		}
		return res;
	}
};
