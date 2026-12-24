/**
 * Author: Simon Lindholm, KISAD TEAM
 * License: CC0
 * Description: Хеш подстроки $[l,r)$ не зависит от её позиции.
 * У всех строк должны совпадать основание и модуль. На Codeforces
 * выберите одно случайное основание от 257 до $mod-2$ для всех строк.
 * Сравнивайте и длины: у хешей возможны коллизии.
 * Usage: StringHash h("ababa"); // h.get(0,3) == h.get(2,5)
 * Time: O(n) на построение, O(1) на запрос.
 */
#pragma once

#include "../contest/ModOps.h"

struct StringHash {
	vector<ll> h, pw;
	StringHash(const string& s, ll base = 911382323)
		: h(sz(s) + 1), pw(sz(s) + 1) {
		pw[0] = 1;
		rep(i,0,sz(s)) {
			pw[i+1] = mul(pw[i], base);
			h[i+1] = add(mul(h[i], base), (unsigned char)s[i]+1);
		}
	}
	ll get(int l, int r) const {
		return sub(h[r], mul(h[l], pw[r-l]));
	}
};
