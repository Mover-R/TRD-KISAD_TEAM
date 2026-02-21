#include<bits/stdc++.h>
//#pragma GCC optimize("O3,unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define int long long
//#define double long double
//#define int short

using ld = long double;
using ll = long long;
using namespace std;
int mod = 1e9 + 7; //1e6 + 3; //1e9 + 9; 998244353;
const int MAXN = 1e6;
const ld eps = 1e-10;

std::mt19937 rnd(std::chrono::high_resolution_clock::now().time_since_epoch().count());

int gcd(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int g = gcd(b, a%b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

ll lcm(ll a, ll b) {
    return (a * b) / gcd(a, b);
}

int add(ll a, ll b, ll mod = mod)  {
    if (a + b > mod) {
        return a + b - mod;
    }
    return a + b;
}

int sub(ll a, ll b, ll mod = mod) {
    if (a - b >= 0) {
        return a - b;
    }
    return (a - b + mod);
}

int mul(ll a, ll b, ll mod = mod) {
    if (a * b < mod) {
        return a * b;
    }
    return (a * b) % mod;
}

int binpow(int a, int p) {
    if (p == 0) {
        return 1;
    }
    if (p % 2) {
        return mul(a, binpow(a, p - 1));
    } else {
        int b = binpow(a, p/2)%mod;
        return mul(b, b);
    }
}

int dv(int a, int b) {
    return mul(a, binpow(b, mod - 2));
}

struct edge {
    int to, w;
};

struct full_edge {
    int from, to, w;
};

vector<int> leafs_ind;
pair<int,int> posib[MAXN];
pair<int,int> d[MAXN], Push[MAXN];
int tin[MAXN], tout[MAXN];
int w[MAXN];
int t = 0;

void dfs(int v, vector<vector<edge>> &g, int p = -1) {
    if (g[v].size() == 1 && v != 0) {
        leafs_ind.push_back(v);
    }
    tin[v] = t++;
    for (auto to:g[v]) {
        if (to.to == p) continue;
        w[v] = add(w[v], to.w);
    }
    for (auto to:g[v]) {
        if (to.to == p) continue;
        posib[to.to] = {mul(to.w, posib[v].first), mul(w[v], posib[v].second)};
        dfs(to.to, g, v);
    }
    tout[v] = t++;
}

pair<int,int> make_frac(int ch, int zn) {
    int g = gcd(ch, zn);
    return {ch/g, zn/g};
}

bool par(int v, int u) {
    if (tin[v] < tin[u] && tout[v] > tout[u]) return 1;
    return 0;
}

pair<int,int> merge(pair<int,int> a, pair<int,int> b) {
    int ch = add(mul(a.first, b.second), mul(b.first, a.second));
    int zn = mul(a.second, b.second);
    return make_frac(ch, zn);
}

pair<int,int> mul_frac(pair<int,int> a, pair<int,int> b) {
    return {mul(a.first, b.first), mul(a.second, b.second)};
}

void push(int v) {
    if (Push[v] == (pair<int,int>){0, 1}) return;

    d[v * 2] = mul_frac(d[v * 2], Push[v]);
    d[v * 2 + 1] = mul_frac(d[v * 2 + 1], Push[v]);

    Push[v * 2] = merge(Push[v * 2], Push[v]);
    Push[v * 2 + 1] = merge(Push[v * 2 + 1], Push[v]);

    Push[v] = {0, 1};
}

void build(int v, int l, int r) {
    Push[v] = {0, 1};
    if (l == r) {
        d[v] = posib[leafs_ind[l]];
        return;
    }
    int m = (r + l) / 2;
    build(v * 2, l, m); build(v * 2 + 1, m + 1, r);
    d[v] = merge(d[v * 2], d[v * 2 + 1]);
}

pair<int,int> get(int v, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) {
        return {0, 1};
    }
    if (l >= ql && r <= qr) {
        return d[v];
    }
    push(v);
    int m = (r + l) / 2;
    auto lv = get(v * 2, l, m, ql, qr);
    auto rv = get(v * 2 + 1, m + 1, r, ql, qr);
    return merge(lv, rv);
}

void change(int v, int l, int r, int ql, int qr, pair<int,int> val) {
    if (ql > r || qr < l) {
        return;
    }
    if (l >= ql && r <= qr) {
        if (Push[v] != pair<int,int>{0, 1}) Push[v] = mul_frac(Push[v], val);
        else Push[v] = val;
        if (d[v].first != d[v].second) d[v] = mul_frac(d[v], Push[v]);
        return;
    }
    push(v);
    int m = (r + l) / 2;
    change(v * 2, l, m, ql, qr, val);
    change(v * 2 + 1, m + 1, r, ql, qr, val);
}

int getL(int v) {
    int l = -1, r = leafs_ind.size() - 1;
    while (r - l > 1) {
        int m = (r + l) / 2;
        if (tin[v] > tin[leafs_ind[m]]) {
            l = m;
        } else {
            r = m;
        }
    }
    return r;
}

int getR(int v) {
    int l = 0, r = leafs_ind.size();
    while (r - l > 1) {
        int m = (r + l) / 2;
        if (tout[v] >= tout[leafs_ind[m]]) {
            l = m;
        } else {
            r = m;
        }
    }
    return l;
}

void solve() {
    int n; cin >> n;
    vector<full_edge> edges(n - 1);
    vector<vector<edge>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b, w; cin >> a >> b >> w;
        a--; b--;
        g[a].push_back({b, w});
        g[b].push_back({a, w});
        edges[i] = {a, b, w};
    }
    posib[0] = {1, 1};
    dfs(0, g);
    build(1, 0, leafs_ind.size() - 1);
    /**/
    for (auto i:leafs_ind) cout << i + 1 << " "; cout << "\n";

    for (int i = 0; i < leafs_ind.size(); i++) 
    cout << posib[leafs_ind[i]].first << "/" << posib[leafs_ind[i]].second << "\n";

    for (int i = 0; i<leafs_ind.size(); i++) 
    cout << w[leafs_ind[i]] << " "; cout << "\n";


    for (int i = 0; i<n; i++) 
    cout << tin[i] << " "; cout << "\n";
    for (int i = 0; i<n; i++) 
    cout << tout[i] << " "; cout << "\n";

    for (int i = 0; i < 4 * n; i++) 
    cout << d[i].first << "/" << d[i].second << " "; cout << "\n";
    
    int q; cin >> q;
    while (q--) {
        int t; cin >> t;
        if (t == 1) {
            int ind, nw; cin >> ind >> nw; ind--;
            int v = edges[ind].from, u = edges[ind].to, pw = edges[ind].w;
            if (!par(v, u)) swap(v, u);

            int ch = mul(w[v], nw);
            int zn = mul(w[v] - pw + nw, pw);

            int l = getL(v), r = getR(v);
            pair<int,int> val = make_frac(ch, zn);
            change(1, 0, leafs_ind.size() - 1, l, r, val);
            /**/
            cout << v+1 << ' ' << u+1 << "   " << l << ' ' << r << "   " << ch << "/" << zn << "\n";
            for (int i = 0; i < 4 * n; i++) 
            cout << d[i].first << "/" << d[i].second << " "; cout << "\n";
            
            w[v] = sub(add(w[v], nw), pw);
            edges[ind].w = nw;       
        } else {
            int v; cin >> v; v--;
            int l = getL(v), r = getR(v);
            auto ans = get(1, 0, leafs_ind.size() - 1, l, r);
            /**/
            cout << q << "," << v+1 << ": " << l << ' ' << r << "  ";
            cout << "ANS: ";
            cout << ans.first << "/" << ans.second << " ";
            
            cout << dv(ans.first, ans.second) << "\n";
        }
    }
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr); cout.tie(0);
    //for (int i = 2; i<MAXN; i++) lg[i] = lg[i/2] + 1;
    //pw[0] = 1; for (int i = 1; i<MAXN; i++) pw[i] = mul(pw[i - 1], p);
    ifstream inputFile("input.txt"); cin.rdbuf(inputFile.rdbuf());
    //ofstream outputFile("output3wa.txt");cout.rdbuf(outputFile.rdbuf());
    int t = 1; //cin >> t;
    //cout << "START";
    while (t--) {
        solve();
        cout << endl;
    }
    return 0;
}
