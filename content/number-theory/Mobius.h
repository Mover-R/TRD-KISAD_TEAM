/**
 * Author: KISAD TEAM
 * Description: Значения $\mu(1),\ldots,\mu(n)$. Переносим вклад
 * каждого делителя $d$ со знаком минус во все его кратные больше $d$.
 * Time: O(n \log n)
 */
#pragma once

vi mobius(int n) {
	vi mu(n + 1);
	if (n > 0) mu[1] = 1;
	for (int d = 1; d <= n / 2; ++d)
		for (int j = 2 * d; j <= n; j += d)
			mu[j] -= mu[d];
	return mu;
}
