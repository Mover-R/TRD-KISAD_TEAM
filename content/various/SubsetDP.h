/**
 * Author: KISAD TEAM
 * Description: На входе $2^n$ стоимостей. Разбей множество $m$ на
 * непустые группы: выдели группу $s$, остальные уже посчитаны
 * для $m \oplus s$. Нулевую подмаску не берём: она не уменьшает $m$.
 * Для SOS DP после обработки бита $b$ можно отбросить и этот бит.
 * В конце $a[m]$ равно сумме исходных $a[s]$ по всем $s \subseteq m$.
 * Time: $O(3^n)$ и $O(n 2^n)$ соответственно.
 */
#pragma once

ll minPartition(const vector<ll>& cost) {
	vector<ll> dp = cost;
	dp[0] = 0;
	for (int m = 1; m < sz(dp); ++m)
		for (int s = m; s; s = (s - 1) & m)
			dp[m] = min(dp[m], cost[s] + dp[m ^ s]);
	return dp.back();
}

vector<ll> subsetSums(vector<ll> a) {
	for (int bit = 1; bit < sz(a); bit <<= 1)
		for (int m = 0; m < sz(a); ++m)
			if (m & bit) a[m] += a[m ^ bit];
	return a;
}
