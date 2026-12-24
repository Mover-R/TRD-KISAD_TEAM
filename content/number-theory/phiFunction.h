/**
 * Author: Håkan Terelius
 * Date: 2009-09-25
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Euler's_totient_function
 * Description: $\phi(n)$ считает числа от $1$ до $n$, взаимно простые с $n$.
 * Решето находит все значения до $n$ включительно: для каждого простого $p$
 * у его кратных убираем долю $1/p$.
 * $\phi(1)=1$, $\phi(p^k)=(p-1)p^{k-1}$, $\phi(n)=n\prod_{p\mid n}(1-1/p)$.
 * Если $\gcd(m,n)=1$, то $\phi(mn)=\phi(m)\phi(n)$.
 *
 * $\sum_{d|n} \phi(d) = n$, $\sum_{1\leq k \leq n, \gcd(k,n)=1} k = n \phi(n)/2, n>1$
 *
 * \textbf{Теорема Эйлера}: $\gcd(a,n)=1\Rightarrow a^{\phi(n)} \equiv 1 \pmod{n}$.
 *
 * \textbf{Малая теорема Ферма}: если $p$ простое и $p\nmid a$,
 * то $a^{p-1} \equiv 1 \pmod{p}$. Для любого целого $a$ верно $a^p\equiv a\pmod p$.
 * Time: O(n \log\log n)
 * Status: Tested
 */
#pragma once

vi eulerPhi(int n) {
	vi phi(n + 1);
	iota(all(phi), 0);
	for (int p = 2; p <= n; ++p) if (phi[p] == p)
		for (int j = p; j <= n; j += p)
			phi[j] -= phi[j] / p;
	return phi;
}
