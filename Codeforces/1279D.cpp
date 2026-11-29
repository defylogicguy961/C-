/*************************
  Author: Defy logic guy
  21:37:54 - 28/11/2026
*************************/
#include <bits/stdc++.h>
using namespace std;
ostream &operator<<(ostream &os, const string &s)
{
    os.write(s.data(), s.size());
    return os;
}
template <typename A, typename B>
ostream &operator<<(ostream &os, const pair<A, B> &p) { return os << "(" << p.first << ", " << p.second << ")"; }
template <typename T>
auto operator<<(ostream &os, const T &c) -> typename enable_if<!is_same<T, string>::value, decltype(c.begin(), c.end(), os)>::type
{
    for (auto it = c.begin(); it != c.end(); it++)
        os << (it == c.begin() ? "{" : ", ") << *it;
    return os << "}";
}
#define dbg(x) cerr << #x << " = " << (x) << '\n';
#define int long long
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
#define maxall(x) *max_element(all(x))
#define minall(x) *min_element(all(x))
#define heap priority_queue
#define pb emplace_back
#define MOD 998244353
#define NAME "1279D"

const int MAXA = 1e6;

int binpow(int a, int b)
{
    int res = 1;
    while (b > 0)
    {
        if (b & 1)
            (res *= a) %= MOD;
        (a *= a) %= MOD;
        b >>= 1;
    }
    return res;
}

int cnt[MAXA + 1], sum[MAXA + 1];

void solve()
{
    int n;
    cin >> n;
    vector<int> inv(MAXA + 1);
    inv[1] = 1;
    for (int i = 2; i <= MAXA; i++)
        inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
    for (int i = 0; i < n; i++)
    {
        int k;
        cin >> k;
        int ik = inv[k];
        for (int j = 0; j < k; j++)
        {
            int g;
            cin >> g;
            cnt[g]++;
            sum[g] = (sum[g] + ik) % MOD;
        }
    }
    int s = 0;
    for (int g = 1; g <= MAXA; g++)
        s = (s + cnt[g] * sum[g]) % MOD;
    int invn = binpow(n, MOD - 2);
    int ans = s * invn % MOD * invn % MOD;
    cout << ans << '\n';
}

signed main()
{
    if (fopen(NAME ".INP", "r"))
    {
        freopen(NAME ".INP", "r", stdin);
        freopen(NAME ".OUT", "w", stdout);
    }

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt = 1;
    // cin >> tt;

    while (tt--)
        solve();

    return 0;
}
