/**
 * Author: KISAD TEAM
 * Description: Минимальная стоимость распила бруса длины $L$. Точки
 * различны и строго внутри бруса. Цена распила равна длине текущего куска.
 * $dp[l][r]$ --- ответ между метками $x_l$ и $x_r$; у соседних меток
 * он равен нулю. Перебираем первый распил $k$ и складываем ответы
 * на двух более коротких отрезках. Аналогично заполняют ДП по подстрокам.
 * Usage: cutCost(10, {7, 4, 5}); // 19
 * Time: O(n^3)
 * Memory: O(n^2)
 */
#pragma once

ll cutCost(int L, vi x) {
	x.push_back(0);
	x.push_back(L);
	sort(all(x));
	int n = sz(x);
	vector<vector<ll>> dp(n, vector<ll>(n));
	for (int len = 2; len < n; ++len) {
		for (int l = 0; l + len < n; ++l) {
			int r = l + len;
			dp[l][r] = LLONG_MAX;
			for (int k = l + 1; k < r; ++k) {
				ll cur = dp[l][k] + dp[k][r] + (x[r] - x[l]);
				dp[l][r] = min(dp[l][r], cur);
			}
		}
	}
	return dp[0][n-1];
}
