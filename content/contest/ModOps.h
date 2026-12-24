/**
 * Author: KISAD TEAM
 * Description: $2\le mod < 2^{31}$. Для add, sub, mul нужны остатки $[0,mod)$.
 * Обратный через НОД есть при $\gcd(a,mod)=1$, иначе ответ $-1$.
 * Степень $mod-2$ годится только для простого модуля и $a\not\equiv 0$.
 */
#pragma once

ll mod = 998244353;
ll add(ll a, ll b) { return a+b >= mod ? a+b-mod : a+b; }
ll sub(ll a, ll b) { return a < b ? a-b+mod : a-b; }
ll mul(ll a, ll b) { return a*b % mod; }

ll binpow(ll a, ll p) {
	ll res = 1;
	a = (a % mod + mod) % mod;
	while (p > 0) {
		if (p & 1) res = mul(res, a);
		a = mul(a, a);
		p >>= 1;
	}
	return res;
}

ll gcd(ll a, ll b, ll& x, ll& y) {
	if (!b) {
		x = a < 0 ? -1 : 1;
		y = 0;
		return abs(a);
	}
	ll d = gcd(b, a % b, y, x);
	y -= a / b * x;
	return d;
}

ll mod_inv(ll a) {
	ll x, y;
	if (gcd(a, mod, x, y) != 1) return -1;
	return (x % mod + mod) % mod;
}

ll mod_inv_prime(ll a) {
	return a % mod ? binpow(a, mod - 2) : -1;
}
