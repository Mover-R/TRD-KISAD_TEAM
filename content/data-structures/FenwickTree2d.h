/**
 * Author: Simon Lindholm
 * Date: 2017-05-11
 * License: CC0
 * Source: folklore
 * Description: Computes sums a[i,j] for all i<I, j<J, and increases single elements a[i,j].
 *  Requires that the elements to be updated are known in advance (call fakeUpdate() before init()).
 * Time: $O(\log^2 N)$. (Use persistent segment trees for $O(\log N)$.)
 * Status: stress-tested
 */
#pragma once

#include "FenwickTree.h"

int t[MAXN][MAXN][MAXN];
int get(int x, int y, int z) {
    int sum = 0;
    for (int i = x; i > 0; i -= i & (-i)) {
        for (int j = y; j > 0; j -= j & (-j)) {
            for (int k = z; k > 0; k -= k & (-k)) {
                sum += t[i][j][k];
            }
        }
    }   
    return sum;
}
void add(int x, int y, int z, int val) {
    for (int i = x; i < MAXN; i += i & (-i)) {
        for (int j = y; j < MAXN; j += j & (-j)) {
            for (int k = z; k < MAXN; k += k & (-k)) {
                t[i][j][k] += val;
            }
        }    
    }
}
int getLR(int x1, int y1, int z1,
          int x2, int y2, int z2) {
    return get(x2, y2, z2) 
    - get(x1-1, y2, z2) - get(x2, y1-1, z2) - get(x2, y2, z1-1)
    + get(x1-1, y1-1, z2) + get(x1-1, y2, z1-1) + get(x2, y1-1, z1-1)
    - get(x1-1, y1-1, z1-1);
}
