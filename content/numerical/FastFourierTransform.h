/**
 * Author: Ludo Pulles, chilli, Simon Lindholm, KISAD TEAM
 * License: CC0
 * Description: FFT переводит коэффициенты многочлена в значения на корнях
 * из единицы. Длина $n$ --- степень двойки. Обратное преобразование
 * \texttt{fft(a, true)} меняет знак угла и делит на $n$.
 * Для свёртки дополняем оба массива нулями, перемножаем значения
 * в каждой точке и возвращаемся к коэффициентам:
 * $c_s=\sum_{i+j=s}a_i b_j$. Целые ответы округляем через \texttt{llround}.
 * При больших коэффициентах возможна потеря точности: см. NTT и FFTMod.
 * Time: O(n \log n)
 */
#pragma once

using C = complex<double>;
using vd = vector<double>;
void fft(vector<C>& a, bool inv = false) {
	int n = sz(a);
	for (int i = 1, j = 0; i < n; ++i) {
		int bit = n / 2;
		while (j & bit) j ^= bit, bit /= 2;
		j ^= bit;
		if (i < j) swap(a[i], a[j]);
	}
	for (int k = 1; k < n; k *= 2) {
		double angle = (inv ? -1 : 1) * acos(-1.0) / k;
		vector<C> w(k);
		rep(j,0,k) w[j] = polar(1.0, angle * j);
		for (int i = 0; i < n; i += 2*k) {
			rep(j,0,k) {
				C x = a[i+j], y = a[i+j+k] * w[j];
				a[i+j] = x + y;
				a[i+j+k] = x - y;
			}
		}
	}
	if (inv) for (C& x : a) x /= n;
}

vd conv(const vd& a, const vd& b) {
	if (a.empty() || b.empty()) return {};
	int size = sz(a) + sz(b) - 1, n = 1;
	while (n < size) n *= 2;
	vector<C> A(all(a)), B(all(b));
	A.resize(n); B.resize(n);
	fft(A); fft(B);
	rep(i,0,n) A[i] *= B[i];
	fft(A, true);
	vd c(size);
	rep(i,0,size) c[i] = A[i].real();
	return c;
}
